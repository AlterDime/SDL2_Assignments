# CSC3150: Game Development Fundamentals with SDL2
## Department of Computer Science
## Assignment Series: "Rectangles Only" - Building Games from Primitive Shapes

---

# Assignment 2: Bouncy Rectangle
## "Paddle and Ball Mechanics" - Collision Detection and Simple Physics

---

**Course:** CSC3150 - Game Development Fundamentals  
**Semester:** Fall 2024  
**Due Date:** TBD  
**Weight:** 7% of final grade  
**Submission Format:** GitHub repository link

---

## Learning Objectives

Upon completion of this assignment, students will be able to:
- Implement realistic ball-wall and ball-paddle collisions
- Manage multiple game objects (ball, paddle) with separate classes
- Handle mouse input for real-time control
- Apply collision response with angle variation based on impact point
- Implement a simple scoring system displayed with primitive shapes
- Design a game state (playing, game over, reset)

---

## Background

The paddle-and-ball mechanic is the foundation of countless arcade classics from Pong to Breakout. In this assignment, you will build a game where a ball bounces around the screen, and the player must keep it in play using a paddle. This introduces you to more sophisticated collision detection and response, as well as the concept of game state management.

All graphics must be implemented using only SDL2 rectangles – no images, no text rendering libraries.

---

## Problem Statement

Develop a C++ application using SDL2 that implements a paddle-and-ball game. The player controls a paddle at the bottom of the screen using the mouse. A ball bounces off the walls and the paddle. If the ball misses the paddle and goes off the bottom edge, the game resets or ends. The player scores points each time the ball hits the paddle.

### Core Requirements (80% of grade)

#### 1. Window and Renderer Setup (5%)
- Reuse the window setup from Assignment 1 (800×600)
- Title: "Assignment 2: Bouncy Rectangle - [Your Name]"
- Maintain proper initialization and shutdown

#### 2. Game Objects (15%)
- **Paddle:**
  - Rectangle: width 100px, height 20px
  - Position: 10px above bottom edge (y = window height - paddle height - 10)
  - Color: Blue (RGB: 0, 0, 255)
  - Controlled by mouse X position (paddle's center follows mouse X, clamped to screen edges)
- **Ball:**
  - Square: 20×20 pixels
  - Starting position: Center of screen
  - Starting velocity: Diagonal with speed 300 pixels per second (randomize direction slightly, e.g., random angle between 30° and 60° from horizontal)
  - Color: Red (RGB: 255, 0, 0)

#### 3. Ball Movement and Wall Collision (20%)
- Ball moves continuously based on its velocity vector (vx, vy)
- Collision with top wall: reverse vy (keep ball inside)
- Collision with left/right walls: reverse vx
- Bottom wall: if ball's bottom > window height → game over / reset (see #5)
- Use precise floating-point positions and rectangle intersection checks

#### 4. Paddle Collision (20%)
- When ball collides with paddle (i.e., ball rectangle overlaps paddle rectangle):
  - Reverse the ball's vertical velocity (make it bounce upward)
  - Adjust horizontal velocity based on where the ball hit relative to paddle center:
    - Compute `relativeHit = (ballCenterX - paddleCenterX) / (paddleWidth/2)`
    - Clamp relativeHit between -1.0 and 1.0
    - New vx = baseSpeed * relativeHit * some factor (e.g., 2.0) + original vx component to maintain energy
    - Ensure ball speed remains constant (normalize and scale)
  - Increase score by 1
  - Prevent multiple collisions in the same frame (move ball slightly above paddle)

#### 5. Game State and Scoring (15%)
- **Score:** Start at 0. Increment each successful paddle hit.
- **Display score:** Draw a row of small squares (10×10) in the top-left corner equal to the current score. Maximum 10 squares (if score > 10, show only 10). Squares can be green.
- **Game Over / Reset:** If ball goes off bottom edge:
  - Stop ball movement, display a "Game Over" message using rectangles? (optional – for simplicity, just reset ball to center with new random direction, reset score to 0, and pause briefly)
  - Implement a short delay (e.g., 1 second) before resetting to allow player to notice.

#### 6. Input Handling (5%)
- Mouse motion controls paddle X position (use `SDL_MOUSEMOTION` or `SDL_GetMouseState`).
- Pressing `R` key resets the game manually (ball to center, random velocity, score 0).

### Bonus Challenges (20% extra credit)

#### 1. Angle-Based Paddle Reflection (10%)
- Instead of simple velocity reversal, compute realistic reflection angle:
  - Treat paddle as a flat surface; ball's incoming angle determines outgoing angle.
  - Add a small random variation to make gameplay less predictable.

#### 2. 7-Segment Score Display (10%)
- Implement a seven-segment display using rectangles to show the score numerically (0–9). Draw digits using 7 segments (each segment a small rectangle).
- Support up to two digits (score 0–99).

#### 3. Visual Polish (5% each)
- Change ball color based on speed (e.g., faster = more red).
- Add a "trail" effect by drawing several faded rectangles behind the ball.
- Show a "flash" when ball hits paddle (white rectangle overlay briefly).

---

## Technical Specifications

### Required Libraries
- SDL2 (version 2.0.10 or higher)
- C++ Standard Library (cmath for math functions)
- No additional libraries

### Build System
Provide a working Makefile or CMakeLists.txt that compiles without warnings (`-Wall -Wextra -std=c++17`).

### Code Structure Requirements

```
assignment2/
├── src/
│   ├── main.cpp
│   ├── Game.cpp/.h
│   ├── Paddle.cpp/.h
│   ├── Ball.cpp/.h
│   └── (optional) ScoreDisplay.cpp/.h
├── Makefile (or CMakeLists.txt)
├── README.md
└── .gitignore
```

#### Class Design Suggestions

**Game class:** Manages main loop, game state (playing, game over), and coordinates updates between paddle and ball. Should contain instances of Paddle, Ball, and ScoreDisplay.

**Paddle class:** Handles position update from mouse, rendering, collision rectangle getter.

**Ball class:** Encapsulates position, velocity, speed. Handles movement, wall collision detection, and paddle collision logic (may need reference to paddle). Renders itself.

**ScoreDisplay class:** Manages score and draws the tally squares (or 7-segment). Gets score from Game.

---

## Deliverables

### 1. Source Code (80%)
- Complete, compilable C++ code meeting all core requirements.
- Code must be well-commented and follow consistent naming conventions.
- No compiler warnings.

### 2. Documentation (20%)
- **README.md** must include:
  - Build instructions (how to compile and run)
  - Controls explanation (mouse controls paddle, R to reset)
  - Description of any implemented bonus features
  - Known bugs or limitations
  - Brief reflection: what was challenging, how you solved it
  - Screenshot(s) of your running game

---

## Evaluation Criteria

| Criteria                        | Weight | Excellent (A) | Satisfactory (C) | Unsatisfactory (F) |
|---------------------------------|--------|---------------|-------------------|---------------------|
| Window/Renderer Setup           | 5%    | Correct init/cleanup | Mostly works | Fails to init |
| Paddle Implementation           | 10%   | Smooth mouse follow, clamped edges | Basic movement | Paddle doesn't move |
| Ball Movement & Wall Collision  | 20%   | Perfect bounce, speed constant, no sticking | Works mostly | Ball goes through walls |
| Paddle Collision                | 20%   | Angle variation based on hit point, speed constant | Simple bounce with no angle change | No collision or bugs |
| Game State & Scoring            | 15%   | Score increments, reset on miss, display works | Score works, reset buggy | No score/reset |
| Input Handling                  | 5%    | Mouse + R key works | Partial | None |
| Code Quality & Structure        | 10%   | Clean, modular, well-commented | Basic separation | Spaghetti code |
| Documentation (README)          | 15%   | Comprehensive, clear, screenshots | Basic info | Missing or poor |

---

## Common Pitfalls to Avoid

1. **Ball sticking to paddle:** After detecting collision, reposition the ball slightly above the paddle to prevent multiple collisions in consecutive frames.
2. **Speed loss after paddle hit:** Always maintain constant ball speed (normalize velocity vector and multiply by desired speed).
3. **Paddle jitter:** Use mouse X directly, but ensure paddle stays within screen bounds.
4. **Collision detection order:** Check paddle collision before updating position for that frame? Actually, update ball position, then check collisions, and adjust if necessary.
5. **Multiple collisions in one frame:** When ball hits both wall and paddle in same frame, handle properly (order matters).
6. **Integer vs float:** Store positions and velocities as floats for smooth movement, but render as ints.

---

## Academic Integrity

This is an individual assignment. All code must be your own. Plagiarism will result in academic penalties.

---

## Submission Instructions

1. Create a private GitHub repository named `csc3150-assignment2`
2. Add your instructor as a collaborator (username provided in class)
3. Ensure all code is committed and pushed by the due date
4. Submit the repository URL to the learning management system

**Late Policy:**
- 0–24 hours: 10% penalty
- 24–48 hours: 25% penalty
- 48+ hours: Not accepted

---

## Hints and Tips

- Start by copying your Assignment 1 structure and modify it.
- For ball speed normalization, use:
  ```cpp
  float speed = 300.0f;
  float length = sqrt(vx*vx + vy*vy);
  vx = (vx / length) * speed;
  vy = (vy / length) * speed;
  ```
- To prevent ball from getting stuck in paddle, after collision set ball Y to paddle Y - ball height.
- For mouse control, in `ProcessInput` you can use:
  ```cpp
  int mouseX, mouseY;
  SDL_GetMouseState(&mouseX, &mouseY);
  // then set paddle position clamped
  ```
- Use `SDL_GetTicks()` for delta time as before.
- Consider adding a small random component to the ball's start direction each reset.

---

*"Bouncing is just controlled falling."*  
— Game Physics Wisdom

---

**End of Assignment 2**