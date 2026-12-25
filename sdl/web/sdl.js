// The browser's side of SDL. Its code for the web was written for Emscripten and calls these functions
// of it. Here they are for Tempra, as far as SDL needs them.
//
// SDL also has pieces of JavaScript inside its C code (`EM_ASM`). They are turned into functions when
// they first run, which a page forbids if it has a Content-Security-Policy without 'unsafe-eval'.

const Success = 0;
const Deferred = 1;
const NotSupported = -1;
const UnknownTarget = -4;
const Failed = -6;
const NoData = -7;

const EventNumbers = {
  keypress: 1, keydown: 2, keyup: 3, wheel: 9, resize: 10, blur: 12, focus: 13, devicemotion: 17, change: 18,
  fullscreenchange: 19, pointerlockchange: 20, visibilitychange: 21, gamepadconnected: 26, gamepaddisconnected: 27,
  beforeunload: 28, canvasresized: 37,
};

// The numbers of `emscripten/dom_pk_codes.h` for the places of keys on a keyboard.
// prettier-ignore
const KeyNumbers = {
  Escape: 0x0001, Digit0: 0x0002, Digit1: 0x0003, Digit2: 0x0004, Digit3: 0x0005, Digit4: 0x0006, Digit5: 0x0007, Digit6:
  0x0008, Digit7: 0x0009, Digit8: 0x000A, Digit9: 0x000B, Minus: 0x000C, Equal: 0x000D, Backspace: 0x000E, Tab: 0x000F,
  KeyQ: 0x0010, KeyW: 0x0011, KeyE: 0x0012, KeyR: 0x0013, KeyT: 0x0014, KeyY: 0x0015, KeyU: 0x0016, KeyI: 0x0017, KeyO:
  0x0018, KeyP: 0x0019, BracketLeft: 0x001A, BracketRight: 0x001B, Enter: 0x001C, ControlLeft: 0x001D, KeyA: 0x001E, KeyS:
  0x001F, KeyD: 0x0020, KeyF: 0x0021, KeyG: 0x0022, KeyH: 0x0023, KeyJ: 0x0024, KeyK: 0x0025, KeyL: 0x0026, Semicolon:
  0x0027, Quote: 0x0028, Backquote: 0x0029, ShiftLeft: 0x002A, Backslash: 0x002B, KeyZ: 0x002C, KeyX: 0x002D, KeyC:
  0x002E, KeyV: 0x002F, KeyB: 0x0030, KeyN: 0x0031, KeyM: 0x0032, Comma: 0x0033, Period: 0x0034, Slash: 0x0035,
  ShiftRight: 0x0036, NumpadMultiply: 0x0037, AltLeft: 0x0038, Space: 0x0039, CapsLock: 0x003A, F1: 0x003B, F2: 0x003C,
  F3: 0x003D, F4: 0x003E, F5: 0x003F, F6: 0x0040, F7: 0x0041, F8: 0x0042, F9: 0x0043, F10: 0x0044, Pause: 0x0045,
  ScrollLock: 0x0046, Numpad7: 0x0047, Numpad8: 0x0048, Numpad9: 0x0049, NumpadSubtract: 0x004A, Numpad4: 0x004B, Numpad5:
  0x004C, Numpad6: 0x004D, NumpadAdd: 0x004E, Numpad1: 0x004F, Numpad2: 0x0050, Numpad3: 0x0051, Numpad0: 0x0052,
  NumpadDecimal: 0x0053, PrintScreen: 0x0054, IntlBackslash: 0x0056, F11: 0x0057, F12: 0x0058, NumpadEqual: 0x0059, F13:
  0x0064, F14: 0x0065, F15: 0x0066, F16: 0x0067, F17: 0x0068, F18: 0x0069, F19: 0x006A, F20: 0x006B, F21: 0x006C, F22:
  0x006D, F23: 0x006E, KanaMode: 0x0070, Lang2: 0x0071, Lang1: 0x0072, IntlRo: 0x0073, F24: 0x0076, Convert: 0x0079,
  NonConvert: 0x007B, IntlYen: 0x007D, NumpadComma: 0x007E, Paste: 0xE00A, MediaTrackPrevious: 0xE010, Cut: 0xE017, Copy:
  0xE018, MediaTrackNext: 0xE019, NumpadEnter: 0xE01C, ControlRight: 0xE01D, AudioVolumeMute: 0xE020, VolumeMute: 0xE020,
  LaunchApp2: 0xE021, MediaPlayPause: 0xE022, MediaStop: 0xE024, Eject: 0xE02C, AudioVolumeDown: 0xE02E, VolumeDown:
  0xE02E, AudioVolumeUp: 0xE030, VolumeUp: 0xE030, BrowserHome: 0xE032, NumpadDivide: 0xE035, AltRight: 0xE038, Help:
  0xE03B, NumLock: 0xE045, Home: 0xE047, ArrowUp: 0xE048, PageUp: 0xE049, ArrowLeft: 0xE04B, ArrowRight: 0xE04D, End:
  0xE04F, ArrowDown: 0xE050, PageDown: 0xE051, Insert: 0xE052, Delete: 0xE053, MetaLeft: 0xE05B, OSLeft: 0xE05B,
  MetaRight: 0xE05C, OSRight: 0xE05C, ContextMenu: 0xE05D, Power: 0xE05E, BrowserSearch: 0xE065, BrowserFavorites: 0xE066,
  BrowserRefresh: 0xE067, BrowserStop: 0xE068, BrowserForward: 0xE069, BrowserBack: 0xE06A, LaunchApp1: 0xE06B,
  LaunchMail: 0xE06C, LaunchMediaPlayer: 0xE06D, MediaSelect: 0xE06D,
};

export default (web) => {
  const encoder = new TextEncoder();
  const Module = {};

  // A program without a canvas of its own in the page gets one.
  if (!web.isNode && document.querySelector("canvas") === null) {
    const canvas = document.createElement("canvas");
    canvas.id = "canvas";
    canvas.tabIndex = 0;
    document.body.prepend(canvas);
  }

  // ------------------------------------------------------------------------------ memory

  /// Writes the fields of a struct of C one after the other, each where C puts it.
  class Writer {
    constructor(address) {
      this.address = address;
      this.view = new DataView(web.memory);
    }
    next(size, count = 1) {
      const place = (this.address + size - 1) & -size;
      this.address = place + size * count;
      return place;
    }
    double(...values) {
      values.forEach((value) => this.view.setFloat64(this.next(8), value, true));
      return this;
    }
    int(...values) {
      values.forEach((value) => this.view.setInt32(this.next(4), value, true));
      return this;
    }
    short(...values) {
      values.forEach((value) => this.view.setInt16(this.next(2), value, true));
      return this;
    }
    /// A text in a field with a fixed size, with a 0 at its end.
    text(value, size) {
      const place = this.next(1, size);
      web.bytes(place, size).fill(0);
      web.putText(value ?? "", place, size - 1);
      return this;
    }
  }

  /// One place for the event that is being told. What C needs of it for longer, it copies.
  let eventPlace = 0;
  function writeEvent() {
    eventPlace ||= web.exports.tempraAllocate(2048);
    return new Writer(eventPlace);
  }

  // --------------------------------------------------------- the JavaScript inside of SDL

  const helpers = {
    Module,
    Browser: { createContext: (canvas) => canvas.getContext("2d") },
    // There are no files in a page. SDL skips a dropped file when this fails.
    FS: {
      mkdir() {
        throw new Error("there are no files in a page");
      },
      readdir: () => [],
      rmdir() {},
    },
    UTF8ToString: (address) => (address === 0 ? "" : web.text(address)),
    stringToUTF8(text, address, size) {
      const count = web.putText(text, address, size - 1);
      web.bytes(address + count, 1)[0] = 0;
      return count;
    },
    stringToNewUTF8(text) {
      const bytes = encoder.encode(text);
      const address = web.exports.tempraAllocate(bytes.length + 1);
      if (address !== 0) {
        const place = web.bytes(address, bytes.length + 1);
        place.set(bytes);
        place[bytes.length] = 0;
      }
      return address;
    },
    lengthBytesUTF8: (text) => encoder.encode(text).length,
    writeArrayToMemory: (values, address) => web.bytes(address, values.length).set(values),
    setValue(address, value, type) {
      const view = new DataView(web.memory);
      switch (type) {
        case "i8": return view.setInt8(address, value);
        case "i16": return view.setInt16(address, value, true);
        case "float": return view.setFloat32(address, value, true);
        case "double": return view.setFloat64(address, value, true);
        default: return view.setInt32(address, value, true);
      }
    },
    dynCall: (signature, address, values = []) => web.call(address, ...values),
    /// Browsers let a page make sounds only after somebody did something in it.
    autoResumeAudioContext(context) {
      for (const name of ["keydown", "pointerdown", "touchstart"]) {
        document.addEventListener(name, () => context.state === "suspended" && context.resume(), { once: true });
      }
    },
  };
  const views = {
    HEAP8: Int8Array, HEAPU8: Uint8Array, HEAP16: Int16Array, HEAPU16: Uint16Array, HEAP32: Int32Array, HEAPU32: Uint32Array,
    HEAPF32: Float32Array, HEAPF64: Float64Array,
  };
  // The views have to be made again when the memory has grown. That is why the pieces reach everything
  // through this object.
  const surroundings = {};
  for (const [name, View] of Object.entries(views)) {
    let made = null;
    Object.defineProperty(surroundings, name, {
      get: () => (made?.buffer === web.memory ? made : (made = new View(web.memory))),
    });
  }
  Object.assign(surroundings, helpers);

  const pieces = new Map();

  function makePiece(address, count) {
    const code = web.text(address);
    for (const [, name] of code.matchAll(/(?<![\w.$])_([A-Za-z]\w*)\s*\(/g)) {
      surroundings[`_${name}`] ??= (...values) => web.exports[name](...values);
    }
    const names = Array.from({ length: count }, (_, i) => `$${i}`);
    return new Function("surroundings", `with (surroundings) { return function (${names}) {${code}\n}; }`)(surroundings);
  }

  /// `signature` has a letter for each value: d and f are 8 bytes long, j too, everything else 4.
  function runPiece(code, signature, values) {
    const kinds = web.text(signature);
    let piece = pieces.get(code);
    if (piece === undefined) {
      piece = makePiece(code, kinds.length);
      pieces.set(code, piece);
    }
    const view = new DataView(web.memory);
    let place = values;
    const read = [...kinds].map((kind) => {
      if (kind === "i" || kind === "p") {
        place += 4;
        return kind === "p" ? view.getUint32(place - 4, true) : view.getInt32(place - 4, true);
      }
      place = ((place + 7) & -8) + 8;
      return kind === "j" ? view.getBigInt64(place - 8, true) : view.getFloat64(place - 8, true);
    });
    return piece(...read);
  }

  // -------------------------------------------------------------------- targets and events

  function find(target) {
    switch (target) {
      case 0: return null;
      case 1: return document;
      case 2: return window;
      case 3: return screen;
      default: return document.querySelector(web.text(target));
    }
  }

  const listeners = new Map();

  /// Emscripten keeps one listener for each event of a target. Without `callback` there is none any more.
  function listen(target, name, callback, user, useCapture, write) {
    if (target === null) {
      return UnknownTarget;
    }
    const known = listeners.get(target) ?? {};
    listeners.set(target, known);
    if (known[name] !== undefined) {
      target.removeEventListener(name, ...known[name]);
      delete known[name];
    }
    if (callback !== 0) {
      const listener = (event) => {
        write?.(event, writeEvent());
        if (web.call(callback, EventNumbers[name], write === undefined ? 0 : eventPlace, user)) {
          event.preventDefault();
        }
        runDeferred(name);
      };
      known[name] = [listener, { capture: useCapture !== 0, passive: false }];
      target.addEventListener(name, ...known[name]);
    }
    return Success;
  }

  /// Browsers allow some things only while they tell of a key or a button that was pressed.
  let deferred = [];
  const allowing = ["keydown", "keyup", "pointerdown", "pointerup"];
  function defer(kind, work) {
    deferred = deferred.filter((one) => one.kind !== kind);
    deferred.push({ kind, work });
    return Deferred;
  }
  function runDeferred(name) {
    if (allowing.includes(name) && navigator.userActivation?.isActive !== false) {
      const now = deferred;
      deferred = [];
      now.forEach((one) => one.work());
    }
  }
  if (!web.isNode) {
    ["pointerdown", "pointerup"].forEach((name) => window.addEventListener(name, () => runDeferred(name)));
  }
  function whenAllowed(kind, isDeferrable, work) {
    if (navigator.userActivation?.isActive) {
      work();
      return Success;
    }
    return isDeferrable ? defer(kind, work) : Failed;
  }

  const writeKey = (event, to) => {
    const code = event.type === "keypress" ? (event.key.length === 1 ? event.key.codePointAt(0) : event.keyCode) : 0;
    to.double(event.timeStamp).int(event.location, event.ctrlKey, event.shiftKey, event.altKey, event.metaKey, event.repeat);
    to.int(code, event.keyCode, event.which).text(event.key, 32).text(event.code, 32).text(event.char, 32).text(event.locale, 32);
  };
  const writeWheel = (event, to) => {
    const box = event.currentTarget.getBoundingClientRect?.() ?? { left: 0, top: 0 };
    to.double(event.timeStamp).int(event.screenX, event.screenY, event.clientX, event.clientY);
    to.int(event.ctrlKey, event.shiftKey, event.altKey, event.metaKey).short(event.button, event.buttons);
    to.int(event.movementX, event.movementY, event.clientX - box.left, event.clientY - box.top, 0, 0, 0);
    to.next(8, 0);
    to.double(event.deltaX, event.deltaY, event.deltaZ).int(event.deltaMode);
  };
  const writeSizes = (event, to) =>
    to.int(event.detail, document.body.clientWidth, document.body.clientHeight, innerWidth, innerHeight, outerWidth, outerHeight,
      scrollY, scrollX);
  const writeFocus = (event, to) => to.text(event.target.nodeName, 128).text(event.target.id, 128);
  const writeFullscreen = (event, to) => {
    const element = document.fullscreenElement;
    to.int(element !== null, document.fullscreenEnabled).text(element?.nodeName, 128).text(element?.id, 128);
    to.int(element?.clientWidth ?? 0, element?.clientHeight ?? 0, screen.width, screen.height);
  };
  const writePointerLock = (event, to) => {
    const element = document.pointerLockElement;
    to.int(element !== null).text(element?.nodeName, 128).text(element?.id, 128);
  };
  const writeVisibility = (event, to) =>
    to.int(document.hidden, ["hidden", "visible", "prerender", "unloaded"].indexOf(document.visibilityState));
  const writeOrientation = (event, to) => {
    const names = ["portrait-primary", "portrait-secondary", "landscape-primary", "landscape-secondary"];
    to.int(1 << Math.max(names.indexOf(screen.orientation.type), 0), screen.orientation.angle);
  };
  const writeMotion = (event, to) => {
    const parts = [event.acceleration, event.accelerationIncludingGravity];
    parts.forEach((part) => to.double(part?.x ?? 0, part?.y ?? 0, part?.z ?? 0));
    const turning = event.rotationRate;
    to.double(turning?.alpha ?? 0, turning?.beta ?? 0, turning?.gamma ?? 0);
    to.int((parts[0] ? 1 : 0) | (parts[1] ? 2 : 0) | (turning ? 4 : 0));
  };

  const forTarget = (name, write) => (target, user, useCapture, callback, thread) =>
    listen(find(target), name, callback, user, useCapture, write);
  const forFixed = (give, name, write) => (user, useCapture, callback, thread) =>
    listen(give(), name, callback, user, useCapture, write);

  // ----------------------------------------------------------------------------- the loop

  /// The function that runs for every picture, and how often.
  const loop = { callback: 0, value: 0, hasValue: false, mode: 1, interval: 1, id: 0, turn: 0 };

  function plan() {
    loop.id = loop.mode === 1 ? requestAnimationFrame(step) : setTimeout(step, loop.mode === 0 ? loop.interval : 0);
  }
  function step() {
    // The next one comes first, so that the program can stop it.
    plan();
    if (loop.mode !== 1 || ++loop.turn % Math.max(loop.interval, 1) === 0) {
      web.call(loop.callback, ...(loop.hasValue ? [loop.value] : []));
    }
    if (web.hasEnded) {
      stopPlan();
    }
  }
  function stopPlan() {
    cancelAnimationFrame(loop.id);
    clearTimeout(loop.id);
  }
  function startLoop(callback, value, hasValue, rate) {
    if (loop.callback === 0) {
      web.stayAlive();
    } else {
      stopPlan();
    }
    Object.assign(loop, { callback, value, hasValue, mode: rate > 0 ? 0 : 1, interval: rate > 0 ? 1000 / rate : 1 });
    plan();
  }

  // -------------------------------------------------------------------------- full screen

  /// What the canvas was like before, while it fills the screen.
  let before = null;

  function requestFullscreen(target, isDeferrable, strategy) {
    const canvas = find(target);
    if (canvas === null) {
      return UnknownTarget;
    }
    if (!document.fullscreenEnabled) {
      return NotSupported;
    }
    const view = new DataView(web.memory);
    const [scale, resolution, filtering, resized, user] = [0, 4, 8, 12, 16].map((at) => view.getInt32(strategy + at, true));
    return whenAllowed("fullscreen", isDeferrable, async () => {
      before ??= { width: canvas.width, height: canvas.height, style: canvas.style.cssText };
      try {
        await canvas.requestFullscreen();
      } catch {
        before = null;
        return;
      }
      canvas.style.width = "100%";
      canvas.style.height = "100%";
      canvas.style.objectFit = scale === 1 ? "fill" : "contain";
      canvas.style.imageRendering = filtering === 1 ? "pixelated" : "";
      if (resolution !== 0) {
        const ratio = resolution === 2 ? devicePixelRatio : 1;
        canvas.width = Math.round(innerWidth * ratio);
        canvas.height = Math.round(innerHeight * ratio);
      }
      if (resized !== 0) {
        web.call(resized, EventNumbers.canvasresized, 0, user);
      }
      const restore = () => {
        if (document.fullscreenElement === null && before !== null) {
          document.removeEventListener("fullscreenchange", restore);
          canvas.width = before.width;
          canvas.height = before.height;
          canvas.style.cssText = before.style;
          before = null;
          if (resized !== 0) {
            web.call(resized, EventNumbers.canvasresized, 0, user);
          }
        }
      };
      document.addEventListener("fullscreenchange", restore);
    });
  }

  // ----------------------------------------------------------------------------- gamepads

  let gamepads = [];

  function writeGamepad(pad, to) {
    const fill = (values) => Array.from({ length: 64 }, (_, i) => values[i] ?? 0);
    to.double(pad.timestamp).int(pad.axes.length, pad.buttons.length);
    to.double(...fill(pad.axes), ...fill(pad.buttons.map((button) => button.value)));
    to.int(...fill(pad.buttons.map((button) => button.pressed)), pad.connected, pad.index).text(pad.id, 64).text(pad.mapping, 64);
  }
  const writeGamepadEvent = (event, to) => writeGamepad(event.gamepad, to);

  // ------------------------------------------------------------------- what the program gets

  const noWebGL = () => 0;
  return {
    emscripten_asm_const_int: (...values) => Number(runPiece(...values)),
    emscripten_asm_const_int_sync_on_main_thread: (...values) => Number(runPiece(...values)),
    emscripten_asm_const_ptr: (...values) => Number(runPiece(...values)),
    emscripten_asm_const_ptr_sync_on_main_thread: (...values) => Number(runPiece(...values)),
    emscripten_asm_const_double: (...values) => Number(runPiece(...values)),
    emscripten_asm_const_double_sync_on_main_thread: (...values) => Number(runPiece(...values)),
    emscripten_asm_const_async_on_main_thread: (...values) => void runPiece(...values),

    emscripten_set_main_loop: (callback, rate) => startLoop(callback, 0, false, rate),
    emscripten_set_main_loop_arg: (callback, value, rate) => startLoop(callback, value, true, rate),
    emscripten_cancel_main_loop() {
      if (loop.callback !== 0) {
        stopPlan();
        loop.callback = 0;
        web.letEnd();
      }
    },
    emscripten_set_main_loop_timing(mode, interval) {
      if (loop.callback === 0) {
        return 1;
      }
      stopPlan();
      Object.assign(loop, { mode, interval });
      plan();
      return 0;
    },
    emscripten_get_main_loop_timing(mode, interval) {
      if (mode !== 0) {
        new Writer(mode).int(loop.mode);
      }
      if (interval !== 0) {
        new Writer(interval).int(loop.interval);
      }
    },
    // The program cannot stop in the middle and go on later.
    emscripten_has_asyncify: () => 0,
    emscripten_sleep() {
      throw new Error("a page cannot wait: use emscripten_set_main_loop instead of a loop");
    },

    emscripten_set_window_title(title) {
      document.title = web.text(title);
    },
    emscripten_get_device_pixel_ratio: () => globalThis.devicePixelRatio ?? 1,
    emscripten_get_screen_size: (width, height) => {
      new Writer(width).int(screen.width);
      new Writer(height).int(screen.height);
    },
    emscripten_set_canvas_element_size(target, width, height) {
      const canvas = find(target);
      if (canvas === null) {
        return UnknownTarget;
      }
      // Even the same size would clear it.
      if (canvas.width !== width || canvas.height !== height) {
        Object.assign(canvas, { width, height });
      }
      return Success;
    },
    emscripten_get_canvas_element_size(target, width, height) {
      const canvas = find(target);
      if (canvas === null) {
        return UnknownTarget;
      }
      new Writer(width).int(canvas.width);
      new Writer(height).int(canvas.height);
      return Success;
    },
    emscripten_get_element_css_size(target, width, height) {
      const element = find(target);
      if (element === null) {
        return UnknownTarget;
      }
      const box = element.getBoundingClientRect?.() ?? { width: innerWidth, height: innerHeight };
      new Writer(width).double(box.width);
      new Writer(height).double(box.height);
      return Success;
    },
    emscripten_set_element_css_size(target, width, height) {
      const element = find(target);
      if (element === null) {
        return UnknownTarget;
      }
      element.style.width = `${width}px`;
      element.style.height = `${height}px`;
      return Success;
    },

    emscripten_set_keydown_callback_on_thread: forTarget("keydown", writeKey),
    emscripten_set_keyup_callback_on_thread: forTarget("keyup", writeKey),
    emscripten_set_keypress_callback_on_thread: forTarget("keypress", writeKey),
    emscripten_set_wheel_callback_on_thread: forTarget("wheel", writeWheel),
    emscripten_set_resize_callback_on_thread: forTarget("resize", writeSizes),
    emscripten_set_focus_callback_on_thread: forTarget("focus", writeFocus),
    emscripten_set_blur_callback_on_thread: forTarget("blur", writeFocus),
    emscripten_set_fullscreenchange_callback_on_thread: forTarget("fullscreenchange", writeFullscreen),
    emscripten_set_pointerlockchange_callback_on_thread: forTarget("pointerlockchange", writePointerLock),
    emscripten_set_visibilitychange_callback_on_thread: forFixed(() => document, "visibilitychange", writeVisibility),
    emscripten_set_orientationchange_callback_on_thread(user, useCapture, callback) {
      return listen(screen.orientation ?? null, "change", callback, user, useCapture, writeOrientation);
    },
    emscripten_set_devicemotion_callback_on_thread: forFixed(() => window, "devicemotion", writeMotion),
    emscripten_set_gamepadconnected_callback_on_thread: forFixed(() => window, "gamepadconnected", writeGamepadEvent),
    emscripten_set_gamepaddisconnected_callback_on_thread: forFixed(() => window, "gamepaddisconnected", writeGamepadEvent),
    emscripten_set_beforeunload_callback_on_thread(user, callback) {
      window.onbeforeunload = callback === 0 ? null : (event) => {
        const answer = web.call(callback, EventNumbers.beforeunload, 0, user);
        if (answer !== 0 && answer !== undefined) {
          event.preventDefault();
        }
      };
      return Success;
    },

    emscripten_compute_dom_pk_code: (code) => KeyNumbers[web.text(code)] ?? 0,

    emscripten_get_fullscreen_status(place) {
      writeFullscreen(null, new Writer(place));
      return Success;
    },
    emscripten_request_fullscreen_strategy: requestFullscreen,
    emscripten_exit_fullscreen() {
      deferred = deferred.filter((one) => one.kind !== "fullscreen");
      if (document.fullscreenElement === null) {
        return Failed;
      }
      document.exitFullscreen();
      return Success;
    },
    emscripten_request_pointerlock(target, isDeferrable) {
      const element = find(target);
      if (element === null) {
        return UnknownTarget;
      }
      if (element.requestPointerLock === undefined) {
        return NotSupported;
      }
      return whenAllowed("pointer lock", isDeferrable, () => element.requestPointerLock()?.catch?.(() => {}));
    },
    emscripten_exit_pointerlock() {
      deferred = deferred.filter((one) => one.kind !== "pointer lock");
      document.exitPointerLock?.();
      return Success;
    },

    emscripten_sample_gamepad_data() {
      gamepads = [...(navigator.getGamepads?.() ?? [])];
      return navigator.getGamepads === undefined ? NotSupported : Success;
    },
    emscripten_get_num_gamepads: () => gamepads.length,
    emscripten_get_gamepad_status(index, place) {
      const pad = gamepads[index];
      if (pad === undefined || pad === null) {
        return NoData;
      }
      writeGamepad(pad, new Writer(place));
      return Success;
    },

    // Alpine's own renderer uses WebGPU, and SDL's draws into the canvas without WebGL.
    emscripten_webgl_init_context_attributes() {},
    emscripten_webgl_create_context: noWebGL,
    emscripten_webgl_get_proc_address: noWebGL,
    emscripten_webgl_destroy_context: () => NotSupported,
    emscripten_webgl_make_context_current: () => NotSupported,
  };
};
