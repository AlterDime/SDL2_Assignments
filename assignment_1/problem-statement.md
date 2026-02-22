# CSC3150: Game Development Fundamentals with SDL2
## Department of Computer Science
## Assignment Series: "Rectangles Only" - Building Games from Primitive Shapes

---

# Assignment 1: Interactive Rectangle Manipulation
## "Moving Square" - Understanding the Game Loop and Input Handling

---

**Course:** CSC3150 - Game Development Fundamentals  
**Semester:** Fall 2024  
**Due Date:** TBD  
**Weight:** 5% of final grade  
**Submission Format:** GitHub repository link

---

## Learning Objectives

Upon completion of this assignment, students will be able to:
- Initialize and properly shut down an SDL2 window and renderer
- Implement a fixed timestep game loop
- Process keyboard input events in real-time
- Apply basic collision detection against screen boundaries
- Structure a C++ project with proper header/source file separation

---

## Background

Before sophisticated game engines existed, developers built entire games using nothing but primitive shapes. This assignment returns to those fundamentals. You will create an interactive application where a simple rectangle responds to user input while respecting the boundaries of its environment.

This foundation will serve as the backbone for all future game development work in this course.

---

## Problem Statement

Develop a C++ application using SDL2 that displays a movable rectangle within a window. The rectangle must respond to arrow key inputs, move at a consistent speed regardless of frame rate, and remain within the visible screen area at all times.

### Core Requirements (80% of grade)

#### 1. Window and Renderer Setup (15%)
- Create a window of dimensions 800×600 pixels
- Title the window "Assignment 1: Moving Square - [Your Name]"
- Initialize SDL2 subsystems appropriately
- Implement proper error checking for all SDL functions
- Ensure all resources are freed on program exit

#### 2. Game Loop Implementation (20%)
- Implement a fixed timestep game loop targeting 60 frames per second
- Separate update and render phases clearly
- Calculate and use delta time for frame-independent movement
- Include a mechanism to limit the frame rate

#### 3. Player Rectangle (15%)
- Draw a filled rectangle of size 50×50 pixels
- Rectangle color: White (RGB: 255, 255, 255)
- Initial position: Center of the screen
- Use SDL_Rect for rectangle representation

#### 4. Input Handling (20%)
- Respond to keyboard arrow keys:
  - Up arrow: Move rectangle up
  - Down arrow: Move rectangle down
  - Left arrow: Move rectangle left
  - Right arrow: Move rectangle right
- Movement speed: 300 pixels per second (independent of frame rate)
- Support smooth movement when multiple keys are held simultaneously
- Implement key repeat behavior intuitively

#### 5. Boundary Collision (10%)
- Prevent the rectangle from moving outside the visible window area
- The rectangle's edges should never cross the window boundaries
- When attempting to move beyond boundaries, the rectangle should stop at the edge
- No "wrapping around" to the opposite side

### Bonus Challenge (20% extra credit)

#### Smooth Edge Sliding (10%)
- When the rectangle hits a boundary while moving diagonally, allow it to continue moving along the boundary axis
- Example: If moving up-left and hitting the top edge, continue moving left only

#### Visual Feedback (10%)
- Change the rectangle's color based on its state:
  - Normal movement: White (255,255,255)
  - At top/bottom edge: Light blue (173,216,230)
  - At left/right edge: Light green (144,238,144)
  - At corner: Light coral (240,128,128)

---

## Technical Specifications

### Required Libraries
- SDL2 (version 2.0.10 or higher)
- C++ Standard Library
- No additional libraries or game engines permitted

### Build System
Provide a working Makefile or CMakeLists.txt that:
- Compiles with appropriate flags (-Wall -Wextra -std=c++17)
- Links against SDL2 properly
- Works on the target platform (specify your development environment)

### Code Structure Requirements

```
assignment1/
├── src/
│   ├── main.cpp
│   ├── Game.cpp
│   ├── Game.h
│   ├── Player.cpp
│   └── Player.h
├── Makefile (or CMakeLists.txt)
├── README.md
└── .gitignore
```

#### Class Specifications

**Game Class:**
- Manages the main game loop
- Handles SDL initialization and cleanup
- Processes events
- Contains the update and render methods
- Tracks delta time and frame timing

**Player Class:**
- Encapsulates player rectangle properties
- Manages position and movement
- Handles boundary validation
- Provides getters/setters as appropriate

---

## Deliverables

### 1. Source Code (70%)
- Complete, compilable C++ code meeting all core requirements
- Code must be well-commented and follow consistent naming conventions
- Header files must include proper include guards
- No compiler warnings when compiled with -Wall -Wextra

### 2. Documentation (20%)
- **README.md** must include:
  - Build instructions
  - Controls explanation
  - Known bugs or limitations
  - Brief reflection on challenges faced and solutions found
  - Screenshot of your running application

### 3. Video Demonstration (10%)
- Screen recording (30-60 seconds) showing:
  - Application startup
  - Movement in all four directions
  - Boundary collision at all four edges
  - Bonus features if implemented
- Upload unlisted to YouTube/Vimeo and include link in README

---

## Evaluation Criteria

| Criteria | Weight | Excellent (A) | Satisfactory (C) | Unsatisfactory (F) |
|----------|--------|---------------|-------------------|---------------------|
| SDL2 Initialization | 15% | Proper init with error checking | Basic init works | Fails to init or crashes |
| Game Loop | 20% | Fixed timestep with delta time | Basic loop works | No clear loop structure |
| Input Handling | 20% | Smooth multi-key, delta-time movement | Basic key response | Unresponsive or buggy |
| Collision | 10% | Perfect boundary enforcement | Mostly works | Rectangle leaves screen |
| Code Quality | 15% | Clean, modular, well-commented | Basic organization | Spaghetti code |
| Documentation | 10% | Comprehensive README | Basic instructions | Missing or poor |
| Video | 10% | Clear, complete demonstration | Shows basics | Missing or unclear |

---

## Common Pitfalls to Avoid

1. **Frame-Dependent Movement:** Moving a fixed number of pixels per frame without delta time will make your game run at different speeds on different machines.

2. **Resource Leaks:** Forgetting to call SDL_DestroyRenderer, SDL_DestroyWindow, and SDL_Quit.

3. **Event Polling:** Only checking for SDL_KEYDOWN without handling key states for smooth movement.

4. **Integer Math:** Using integer division or truncation when calculating positions with delta time.

5. **Boundary Edge Cases:** Checking only the rectangle's origin point rather than all edges.

---

## Academic Integrity

This is an individual assignment. While discussion of concepts is encouraged, all code submitted must be your own work. Code plagiarism will result in:

- First offense: Zero on assignment and academic integrity violation report
- Second offense: Automatic failure of course

The following are NOT permitted:
- Copying code from online sources
- Sharing code with classmates
- Using AI to generate complete solutions
- Posting your solution publicly during the semester

---

## Submission Instructions

1. Create a private GitHub repository named `csc3150-assignment1`
2. Add your instructor as a collaborator (username: provided in class)
3. Ensure all code is committed and pushed by the due date
4. Submit the repository URL to the learning management system

**Late Policy:** 
- 0-24 hours: 10% penalty
- 24-48 hours: 25% penalty
- 48+ hours: Not accepted

---

## Getting Help

- **Office Hours:** [Insert schedule]
- **Piazza:** [Insert link]
- **SDL2 Documentation:** https://wiki.libsdl.org/
- **Recommended Reading:** "Game Programming Patterns" by Robert Nystrom (Chapter on Game Loop)

---

*"The journey of a thousand games begins with a single rectangle."*  
— Ancient Game Developer Proverb

---

# Appendix: Starter Code Skeleton

```cpp
// Game.h
#pragma once
#include <SDL2/SDL.h>

class Game {
public:
    Game();
    ~Game();
    
    bool Initialize();
    void RunLoop();
    void Shutdown();
    
private:
    void ProcessInput();
    void Update(float deltaTime);
    void Render();
    
    SDL_Window* mWindow;
    SDL_Renderer* mRenderer;
    bool mIsRunning;
    Uint32 mTicksCount;
};

// main.cpp
#include "Game.h"

int main(int argc, char** argv) {
    Game game;
    
    if (!game.Initialize()) {
        return 1;
    }
    
    game.RunLoop();
    game.Shutdown();
    
    return 0;
}
```

---

**End of Assignment 1**