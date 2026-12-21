# Demo & Results

*(TODO: Template — document your final working haptic controller with required photos, demo video, peer-testing observations, credits, and AI disclosure. See [Project Requirements](project-requirements.md) for delivery formats: public GitHub Pages or private GitBuilding PDF.)*

## Final Controller Photos

*(TODO: Place final high-resolution photos in `docs/images/` and embed them below:)*

- **Hands-On Interaction:** *(TODO: Photo of the final 3D-printed controller while a user is interacting, focusing on their hands.)*
- **Internal Hardware & Assembly:** *(TODO: Photo showing the final internal electronic components, mounts, and M3 fasteners inside the housing.)*

## Demo Video

*(TODO: Recommended: record a 30–60 s video showing the controller and haptic feedback alongside the visual/interactive experience. Upload it to YouTube — e.g., unlisted — Vimeo, or BHT Cloud and paste the link below. Do not commit large `.mp4` files to Git.)*

- **Video Link:** *(TODO: Paste URL here)*

## Interactive Experience / Video Game

- **Screenshots:** *(TODO: Add 1–2 screenshots in `docs/images/` showing how your final video game or interactive experience looks in action.)*
- **Playable Link or Embedded p5.js App:** *(TODO: Below is the starter **Haptic Cues Player** example built in p5.js + WebSerial (`software/p5js/haptic_cues_player/`) for `vibrotactile_cues_manager.ino`. Replace this embed with your team's own p5.js / Three.js `<iframe>` — keeping `allow="serial"` if using WebSerial — or paste a playable link to GitHub Pages, p5.js Web Editor, or itch.io.)*

<style>
/* Phones: wrap long code paths so the page does not get wider than the screen */
@media (max-width: 640px) {
  .wrapper code { overflow-wrap: anywhere; }
}
.hcp-frame.hcp-full { border-left: none !important; border-right: none !important; }
</style>

<div class="hcp-frame" style="border:1px solid #000;overflow:hidden;margin:12px 0 22px 0;background:#ccc;">
  <iframe id="hcp-iframe" src="haptic-cues-player/index.html" allow="serial" scrolling="no" title="Interactive Haptic Cues Player (p5.js + WebSerial)" style="display:block;width:100%;height:680px;border:none;overflow:hidden;"></iframe>
</div>
<script>
// Phones: stretch the player to the full screen width (past the menu column and page padding)
function fitHcpFrame() {
  var fr = document.querySelector(".hcp-frame");
  if (!fr) return;
  fr.style.marginLeft = fr.style.marginRight = "0";
  fr.classList.remove("hcp-full");
  if (window.innerWidth <= 640) {
    var r = fr.getBoundingClientRect();
    fr.style.marginLeft = -r.left + "px";
    fr.style.marginRight = -(document.documentElement.clientWidth - r.right) + "px";
    fr.classList.add("hcp-full");
  }
}
fitHcpFrame();
window.addEventListener("resize", fitHcpFrame);
// Phones: tell the player where it is on screen, so its plot can stay in view
function postHcpViewport() {
  var f = document.getElementById("hcp-iframe");
  if (f && f.contentWindow) {
    f.contentWindow.postMessage({ type: "hcp-viewport", top: f.getBoundingClientRect().top }, "*");
  }
}
window.addEventListener("scroll", postHcpViewport, { passive: true });
window.addEventListener("resize", postHcpViewport);
window.addEventListener("message", function (e) {
  if (e.data && e.data.type === "hcp-height" && typeof e.data.height === "number") {
    var f = document.getElementById("hcp-iframe");
    if (f) f.style.height = (e.data.height + 6) + "px";
  }
});
</script>

## Peer-Testing Observations & Refinements

- **What Worked Well:** *(TODO: Summarize how classmates perceived your haptic cues during hands-on testing.)*
- **Refinements & Future Work:** *(TODO: Note key improvements made after feedback and ideas for future iterations.)*

## Credits & AI Disclosure

- **GLASBOX Makerspace:** *(TODO: Credit [GLASBOX Makerspace](https://projekt.bht-berlin.de/zukunftstadt/glasbox) if you received support or 3D printing collaboration from them.)*
- **AI Transparency:** *(TODO: Ensure `AI_USAGE.md` at the repository root is finalized in compliance with the [BHT Berlin AI Guideline (Amtliche Mitteilung Nr. 26/2026, PDF)](https://www.bht-berlin.de/fileadmin/oe/pressestelle/amtliche_mitteilung/2026/amtliche_mitteilung_26-2026.pdf).)*
