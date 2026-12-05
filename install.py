from pathlib import Path
import shutil,json
src=Path(__file__).resolve().parent
home=Path.home(); dest=home/'.local/share/waytop-companion'
shutil.copytree(src,dest,dirs_exist_ok=True) if src!=dest else None
host=dest/'host.py';host.chmod(0o755)
manifest={'name':'waytop_companion','description':'Local Waytop bridge','path':str(host),'type':'stdio','allowed_extensions':['waytop-companion@local']}
for folder in (home/'.mozilla/native-messaging-hosts',home/'.zen/native-messaging-hosts'):
    folder.mkdir(parents=True,exist_ok=True);(folder/'waytop_companion.json').write_text(json.dumps(manifest,indent=2))
print('Load this manifest in about:debugging:',dest/'extension/manifest.json')
