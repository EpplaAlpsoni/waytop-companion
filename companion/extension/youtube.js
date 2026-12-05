function attach(){const controls=document.querySelector('.ytp-right-controls');if(!controls||controls.querySelector('.waytop-button'))return;const b=document.createElement('button');b.className='ytp-button waytop-button';b.title='Open in Waytop';b.textContent='▣';b.style.fontSize='24px';b.onclick=async()=>{const v=document.querySelector('video');try{const r=await browser.runtime.sendMessage({action:'open',url:location.href,size:(await browser.storage.local.get('size')).size||'480x270'});if(!r.ok)throw Error(r.error);v?.pause();}catch(e){alert('Waytop: '+e.message);}};controls.prepend(b);}setInterval(attach,1000);attach();

function playingVideo() {
  const player = document.querySelector('#movie_player');
  const v = player?.querySelector('video') || document.querySelector('video');
  return !!v && document.visibilityState === 'visible' && !v.ended && !v.seeking && v.readyState >= 2 && v.videoWidth > 0 && !player?.classList.contains('ad-showing');
}
browser.runtime.onMessage.addListener(msg => {
  if (msg.action === 'video-check') return Promise.resolve({playing:playingVideo()});
});
setInterval(() => {
  const b = document.querySelector('.waytop-button');
  if (b) { b.disabled = !playingVideo(); b.style.opacity = b.disabled ? '.35' : '1'; }
}, 250);
