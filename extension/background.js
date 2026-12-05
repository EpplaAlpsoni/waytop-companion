async function eligible(tab) {
  if (!tab || !tab.active || !tab.url) return false;
  try {
    const win = await browser.windows.get(tab.windowId);
    if (!win.focused) return false;
    const u = new URL(tab.url);
    if (u.origin !== 'https://www.youtube.com' || !(u.pathname === '/watch' || u.pathname.startsWith('/shorts/'))) return false;
    const r = await browser.tabs.sendMessage(tab.id, {action:'video-check'});
    const latest = await browser.tabs.get(tab.id);
    const currentWindow = await browser.windows.get(tab.windowId);
    return !!r?.playing && latest.active && latest.url === tab.url && currentWindow.focused;
  } catch (_) { return false; }
}
async function activeTab() {
  return (await browser.tabs.query({active:true,lastFocusedWindow:true}))[0];
}
browser.runtime.onMessage.addListener(async (msg,sender) => {
  if (msg.action === 'open' || msg.action === 'status') {
    const tab = sender.tab || await activeTab();
    const canOpen = await eligible(tab);
    if (msg.action === 'open') {
      if (!canOpen) return {ok:false,error:'Focus a YouTube tab with a loaded video.'};
      return browser.runtime.sendNativeMessage('waytop_companion',{action:'open',url:tab.url,size:msg.size});
    }
    const state = await browser.runtime.sendNativeMessage('waytop_companion',{action:'status'});
    return {...state,canOpen};
  }
  if (['toggle','quit'].includes(msg.action)) return browser.runtime.sendNativeMessage('waytop_companion',{action:msg.action});
  return {ok:false,error:'Unknown action'};
});
