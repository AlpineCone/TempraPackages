// Does what a person would do in the page, and tells run.py what the program has said.
document.addEventListener("tempraend", () => {
  const lines = [...document.querySelectorAll("#output > div")].map((line) => line.textContent);
  fetch("/", { method: "POST", body: lines.join("\n") });
});

export default () => ({
  pressKey(isDown) {
    const kind = isDown ? "keydown" : "keyup";
    window.dispatchEvent(new KeyboardEvent(kind, { code: "ArrowRight", key: "ArrowRight", keyCode: 39, bubbles: true }));
  },
  movePointer(x, y) {
    const place = { clientX: x, clientY: y, pointerId: 1, pointerType: "mouse", isPrimary: true, bubbles: true };
    document.querySelector("canvas").dispatchEvent(new PointerEvent("pointermove", place));
  },
  turnWheel(distance) {
    document.querySelector("canvas").dispatchEvent(new WheelEvent("wheel", { deltaY: distance, bubbles: true }));
  },
  /// The color of a pixel in the canvas, as 0xRRGGBB.
  colorAt(x, y) {
    const [red, green, blue] = document.querySelector("canvas").getContext("2d").getImageData(x, y, 1, 1).data;
    return (red << 16) | (green << 8) | blue;
  },
});
