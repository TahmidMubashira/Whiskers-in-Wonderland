#  Whiskers in Wonderland

> A captivating 2D adventure game built from scratch using C++ and the iGraphics rendering library, featuring custom movement physics, robust collision detection, and smooth sprite animations.

---

##  Project Overview

**Whiskers in Wonderland** is a lightweight, responsive 2D adventure game developed using pure **C++** and the rendering layer of **iGraphics**. The project brings object-oriented programming concepts to life within a game-loop architecture, implementing everything from foundational kinematic motion and axis-aligned bounding box (AABB) collisions to responsive asset rendering. 

###  Key Features
* **Dynamic Player Mechanics:** Fluid player movement, jumping capabilities, and state-driven animations tailored to user input.
* **Pixel-Accurate Collision Detection:** Custom math engines tracking object-to-object and object-to-environment bounds to accurately manage gameplay obstacles.
* **Real-time Scoring & Progress Tracking:** Active game state logic monitoring collection scores, current health bars, and milestone progressions.
* **Immersive Visual Animations:** Custom timing loops configured on top of iGraphics to handle sprite sheet transitions smoothly without locking up the main game thread.
* **Clean OOP Design Patterns:** Encapsulated classes governing the behavior of entities like `Player`, `Enemy`, `Collectible`, and `LevelManager`.

---

##  Tech Stack & Concepts

* **Language:** C++ (Object-Oriented Architecture)
* **Graphics Library:** iGraphics (OpenGL wrapper for basic 2D structural drawing and asset placement)
* **Design Paradigms:**
  * **Encapsulation:** Segregating game entities into isolated classes.
  * **Game Loop Engine:** Separated processes monitoring the traditional sequence: *Input Handling ➔ Physics Updates ➔ Render Screen*.
