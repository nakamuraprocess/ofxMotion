# ofxMotion

Motion graphics tools for openFrameworks.

## Prerequisites

* openFrameworks v0.12.1 (`of_v0.12.1_vs_64_release`)
* Visual Studio 2022 (Platform Toolset v143)
* Windows 64-bit

**Note**: This code has not been tested on Xcode, iOS, Android, or Raspberry Pi.

## Features

This add-on is designed to let you create motion graphics in your own apps.

* Motions can be implemented easily and quickly.
* New motions can be added easily.
* Motion graphics can be integrated with just a few lines of code.
* Shapes (rect, circle, triangle), images, textures, text and FBOs can be animated.
* Transform motions and color motions can be combined freely.

## Dependencies

* [ofxEasing](https://github.com/arturoc/ofxEasing)

## Installation

1. Clone this repository and ofxEasing into the `addons` folder of openFrameworks.

   ```bash
   cd of_v0.12.1_vs_64_release/addons
   git clone https://github.com/nakamuraprocess/ofxMotion.git
   git clone https://github.com/arturoc/ofxEasing.git
   ```

2. Create a project with the Project Generator and add `ofxMotion` and `ofxEasing`.

## Usage

```cpp
// ofApp.h
#include "ofxMotion2D.h"

ofxMotion2D motion;
float now = 0.0f;
```

```cpp
// ofApp.cpp
void ofApp::setup() {
    motion.setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveLinear>());
    motion.setMotionColor(std::make_unique<DefaultColor>());
    // Pass the current time of your clock, so start*() can be called right after setup()
    motion.setup(now, ofxMotion2D::DrawMode::RECT, glm::vec2(100, 100), glm::vec2(1.0, 1.0),
                 50, 50, 0.0f, ofColor(255, 0, 0), ofxMotion2D::AnchorMode::ANCHOR_CENTER);

    // Move 500px to the right in 2 seconds
    motion.getMotionTransform()->startMoveLinear(glm::vec2(500, 0), 2.0, 0.0, ofxeasing::cubic::easeOut);
}

void ofApp::update() {
    now += ofGetLastFrameTime();
    motion.update(now);
}

void ofApp::draw() {
    motion.draw();
}
```

### Removing finished motions

`isAlive()` returns `false` when both the transform motion and the color motion are `DONE`.
It is updated in `update()`, so finished instances can be removed from a container at any time.
Once it becomes `false`, it stays `false` even if a motion is started again (until `setup()` is called again).

`DefaultTransform` and `DefaultColor` are `DONE` from the start, so they do not keep an instance alive.
For example, a motion with `MoveLinear` and `DefaultColor` becomes not alive when `MoveLinear` finishes.

```cpp
std::vector<std::unique_ptr<ofxMotion2D>> motions;

motions.erase(std::remove_if(motions.begin(), motions.end(),
    [](const auto& m) { return !m->isAlive(); }), motions.end());
```

Use `bStateDisplay` (the last argument of `setup()`) to keep drawing a motion after it has finished.

## Motions

### Transform (2D) — `OFX_MOTION_2D::`

| Class | Start method | Description |
| --- | --- | --- |
| `DefaultTransform` | — | No motion |
| `MoveLinear` | `startMoveLinear()` | Linear movement |
| `MoveCurve` | `startMoveCurve()` | Curved movement |
| `MoveCircle` | `startMoveCircle()` | Circular movement |
| `MoveRadial` | `startMoveRadial()` | Radial movement from a center |
| `Rotate` | `startRotate()` | Rotation |
| `Scale` | `startScale()` | Scaling |
| `Bounce` | `startBounce()` | Bounce |
| `SineWaveNoise` | `startSineWaveNoise()` | Noise movement based on a sine wave |
| `Oscillate` | `startOscillate()` | Back-and-forth movement of position, rotation or scale (pendulum, heartbeat) |
| `Shake` | `startShake()` | Shaking that fades out |
| `Spring` | `startSpring()` | Spring movement toward a target (physics) |
| `Projectile` | `startProjectile()` | Parabolic movement with velocity and gravity |
| `Spiral` | `startSpiral()` | Spiral movement |
| `Path` | `startPath()` | Movement along a path of points |
| `Orbit` | `startOrbit()` | Revolution around any point |
| `Skew` | `startSkew()` | Skewing |
| `Flip` | `startFlip()` | Flipping like a card |
| `Parallel` | `add()` + the start method of each child | Runs several transform motions at the same time |

### Transform (3D) — `OFX_MOTION_3D::`

| Class | Start method | Description |
| --- | --- | --- |
| `DefaultTransform` | — | No motion |
| `MoveLinear` | `startMoveLinear()` | Linear movement |
| `Spin` | `startSpin()` | Rotation around an axis |
| `Scale` | `startScale()` | Scaling on each axis |
| `MoveCurve` | `startMoveCurve()` | Movement bulging in a given direction |
| `Orbit` | `startOrbit()` | Revolution around a point on any axis |
| `Path` | `startPath()` | Movement along a path of 3D points |
| `Oscillate` | `startOscillate()` | Back-and-forth movement of position, rotation or scale |
| `SineWaveNoise` | `startSineWaveNoise()` | Wandering with 3D noise |
| `Bounce` | `startBounce()` | Bouncing that gets lower until it stops |
| `Shake` | `startShake()` | Shaking that fades out |
| `Helix` | `startHelix()` | Movement along a helix |
| `LookAt` | `startLookAt()` | Turning to face a target |
| `Parallel` | — | Runs several motions at the same time |

`ofxMotion3D::setup()` takes a draw mode (`BOX`, `SPHERE`, `ICO_SPHERE`, `CONE`, `CYLINDER`, `PLANE`, `MESH`, `NONE`) and `draw()` draws the shape.
Use `begin()` / `end()` to draw your own shapes with the position, orientation and scale of the motion.
The orientation is held as a quaternion (`glm::quat`). `Path` (with `bOrient`) and `LookAt` turn the forward axis (`setForwardAxis()`, default +X) toward the target.

### Color

| Class | Start method | Description |
| --- | --- | --- |
| `DefaultColor` | — | No color change |
| `ColorGradation` | `startColorGradation()` | Color gradation |
| `FadeInFadeOut` | `startFadeInFadeOut()` / `startFadeOutForce()` | Fade in and fade out |
| `Blink` | `startBlink()` | Switches between two colors, or hides and shows, a number of times |
| `Flash` | `startFlash()` | Flashes a color and goes back to the original color |
| `Pulse` | `startPulse()` | Goes back and forth between two colors |
| `HueCycle` | `startHueCycle()` | Rotates the hue like a rainbow |
| `MultiGradation` | `startMultiGradation()` | Changes through three or more colors in order |
| `Flicker` | `startFlicker()` | Flickers irregularly (brightness or alpha) |
| `Brightness` | `startBrightness()` | Changes only the brightness |
| `Saturation` | `startSaturation()` | Changes only the saturation |

`setColorSpace(MotionColor::COLOR_SPACE_HSB)` makes `ColorGradation`, `MultiGradation`, `Flash` and `Pulse` interpolate in HSB, so the middle colors stay vivid.

Images, textures and FBOs use only the alpha of the color motion by default. Call `setTint(true)` on `ofxMotion2D` to tint them with the color.

## Draw modes

`RECT`, `CIRCLE`, `TRIANGLE`, `IMAGE`, `TEXTURE`, `TEXT`, `FBO`, `NONE`

## Anchor modes

`ANCHOR_CENTER`, `ANCHOR_BOTTOM_CENTER`, `ANCHOR_TOP_LEFT`, `ANCHOR_TOP_RIGHT`, `ANCHOR_BOTTOM_LEFT`, `ANCHOR_BOTTOM_RIGHT`

## Examples

| Example | Description |
| --- | --- |
| `example_all` | All motions |
| `example_anchor` | Anchor modes |
| `example_images_Interaction` | Image motions with mouse interaction |
| `example_images_move_linear` | Linear movement of images |
| `example_move_curve` | Curved movement |

## License

MIT License. See [LICENSE](LICENSE).

ofxEasing is distributed under its own license. See the ofxEasing repository for details.
