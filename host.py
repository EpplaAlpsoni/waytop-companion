#!/usr/bin/env python3
import json, struct, sys, subprocess, pathlib, urllib.parse, os
binary=pathlib.Path.home()/'waytop/waytop'
statefile=pathlib.Path(__file__).with_name('state.json')
def status():
    try:
        s=json.loads(statefile.read_text())
        pid=int(s['pid'])
        if pathlib.Path(f'/proc/{pid}/exe').resolve(strict=True)!=binary.resolve(): raise ValueError()
        if pathlib.Path(f'/proc/{pid}/stat').read_text().split(') ',1)[1].startswith('Z'): raise ValueError()
        return s
    except (OSError,ValueError,KeyError): return {'running':False,'interaction':None}
def save(s):
    statefile.write_text(json.dumps(s))
    return s
def run(m):
    action=m.get('action')
    if not os.access(binary,os.X_OK): raise ValueError('Waytop executable not found at '+str(binary))
    if action=='status': return {'ok':True,**status()}
    if action=='open':
        u=urllib.parse.urlsplit(m.get('url',''))
        if u.scheme!='https' or u.hostname not in ('www.youtube.com','youtube.com','youtu.be') or not (u.path=='/watch' or u.path.startswith('/shorts/') or u.hostname=='youtu.be'): raise ValueError('Open a YouTube video first.')
        size=m.get('size','480x270')
        if size not in ('320x180','480x270','640x360'): raise ValueError('Invalid size')
        try: subprocess.run([str(binary),'-c','quit'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=2)
        except subprocess.TimeoutExpired: pass
        log=open(pathlib.Path(__file__).with_name('waytop.log'),'ab')
        with log: proc=subprocess.Popen([str(binary),'-s',size,u.geturl()],stdin=subprocess.DEVNULL,stdout=log,stderr=log,start_new_session=True)
        save({'running':True,'pid':proc.pid,'interaction':True,'size':size})
    elif action in ('toggle','quit'):
        s=status()
        if not s['running']: raise ValueError('No companion-managed overlay running.')
        subprocess.run([str(binary),'-c',action],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=5,check=True)
        if action=='quit': save({'running':False,'interaction':None})
        else:
            s['interaction']=not s['interaction'];save(s)
    else: raise ValueError('Unknown action')
    return {'ok':True,**status()}
while True:
    h=sys.stdin.buffer.read(4)
    if len(h)!=4: break
    n=struct.unpack('=I',h)[0]
    if n>1048576: break
    try: result=run(json.loads(sys.stdin.buffer.read(n)))
    except Exception as e: result={'ok':False,'error':str(e)}
    data=json.dumps(result).encode();sys.stdout.buffer.write(struct.pack('=I',len(data))+data);sys.stdout.buffer.flush()
