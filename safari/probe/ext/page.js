chrome.runtime.sendNativeMessage("com.macsafari.probe", { ping: 1 }, function (r) {
  document.title = "result: " + (r ? r.answer : "error " + (chrome.runtime.lastError && chrome.runtime.lastError.message));
});
