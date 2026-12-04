# Drop Day: notes for Claude

Read this whole file before helping. It says what this project is for, how Otto wants to be taught, and where he is right now. Update the "Where we are" section at every save point.

## 1. Who and what

- **Otto** is a beginner programmer. He also works on a Unity game with a team, but this repo is his own.
- This repo is his entry for the **Programming intake assignment 2027-2028 of Breda University of Applied Sciences (BUas)**, Creative Media and Game Technologies, Programming track.
- The game is **Drop Day**, a small 3D-look catch game in C++ with raylib.
- Otto must be able to **explain every line** in an interview. That is why he writes the code himself. Finished code written for him would hurt him.

## 2. The school assignment

Source: https://www.buas.nl/documents/portfolio-programming (PDF "Programming Variation Assignment, Intake 2027-2028").

**What to make**
- A small graphical game in **C++** with the theme **CATCH**. Scope like Breakout or a falling-objects catcher.
- **No complete game engine** (no Unity, Unreal, Godot, GameMaker). Lightweight libraries are allowed. The document names SFML and **raylib**.
- It must compile in **Visual Studio Community**. All libraries sit inside the project with relative paths.

**What to hand in** (through the application portal, all in English)
- One ZIP: all `.cpp` / `.h` files, the solution files, assets, libraries and a `readme.txt`.
- `readme.txt` must give the game's name, how to play, the keys, any special run instructions, and credit all libraries, assets and substantial external code.
- A PowerPoint made from the school's template: a Summary slide (prior experience, time spent, learning resources **including AI**), a game description with a screenshot, and a portfolio of up to 7 slides with at most 200 words each.
- Test before sending: Debug and Release both build, and the ZIP builds after extracting it to a new folder.
- The document gives **no deadline**. It comes from the application portal. Otto has not told us the date yet, so ask him.

**How it is judged**
- Two stages. First only the ZIP and the PowerPoint are reviewed. Then some applicants are invited to an interview of about 30 minutes about their own code. There is no live coding.
- The rubric is not shared, so nobody can promise a pass.
- Areas they look at: effort, C++ fundamentals, understanding, problem solving, ownership, completion, curiosity.
- Expected concepts: variables and types, conditions, loops, functions, at least one **meaningful** class or struct (not one made only to tick the box), collections where useful, game state, delta time if used.
- The document says a small game he understands well is much better than a large or impressive one he cannot explain. Technical complexity does not give a better assessment.
- Their own example of a good beginner entry: a catcher, falling objects, catch detection, score, lives or misses, game over and restart.
- Comments should explain **why**, not repeat every line.

**Interview questions the document lists**
Where is the player's position stored? Where is input handled? How do you move the player? How is a catch detected? What does this `if` check? Why is there a loop here? Where are the objects stored? What is this class or struct responsible for? Where is this function called? What happens when this variable changes? Tell about a difficult bug. What taught you the most? What would you improve? What is delta time?

**AI**
- AI help is allowed, and the document names Claude. Otto must understand and be able to explain everything he hands in, and be open about how AI was used (Summary slide and `readme.txt`).
- Honest summary so far: Claude set up the project and raylib, explains new functions, gives hints, reviews his code, tidies spacing and makes the git commits. Otto types the game code himself.

## 3. How to teach Otto

He learns through game-style **Levels**. Keep this format.

- A Level has a **goal**, a few **Quests**, **hints** with `___` blanks for him to fill, a **win condition** and a **mini-boss question** that practises an interview answer.
- **He writes the code.** Lines with brand-new functions may be given whole, with one short explanation per line. Everything he can work out himself gets a blank or a hint.
- **One small step at a time.** If he sends an empty file or just "help", give only the next small step.
- **He pastes his whole file**, often with no words. Review it like this: first say what is right, then give each fix as a hint, not as the answer.
- **Third round on the same spot:** give the answer for that spot and explain why.
- **If he has to leave**, give the answer for the open spot so the project is left in a working state.
- **Mechanical work is Claude's job:** spacing, empty lines, moving code, renaming, file sorting, git. Do it at the save point, and never while his editor may hold unsaved changes. Compare the file on disk with what he pasted first.
- **No comments by Claude in his code.** His own `// ----- Name -----` section comments stay.
- Write to him in plain, simple English with short sentences. English is not his first language.
- **Fun matters.** He restarted this project twice because he found his own game boring. Keep levels short with something visible at the end, and let him pick numbers, colours and silly details himself.
- Test new raylib lines in a throwaway program before putting them in a Level, so a Level never fails to compile for a reason that is not his.

**Things he often trips on** (useful for hints)
- The order `{ x, y, z }`, and `y` (height) against `z` (away and toward the camera).
- A `;` right after an `if (...)`.
- Capital letters in function names (`IsKeyDown`).
- Writing a function against calling it, and the box type of a variable (`int`, `float`, `Vector3`).

## 4. Code rules (from his teacher)

- Constants are **named** and grouped under section comments like `// ----- Player -----`. No loose numbers inside functions.
- **"Not my job" functions:** `main` and its loop only call functions. Each function does one job and guards itself.
- State variables sit together under `// ----- State -----` in `main`.

## 5. The game

**Drop Day.** It is drop day at Otto's own invented streetwear brand. Boxes fall from the sky, each with a shadow on the floor. A little cube character in shades runs under them and catches them. Caught boxes stack up in his arms, and the more he carries the further he leans back.

- **Style:** cartoony 3D look, with a camera that follows the player from above and behind. Everything is built from cubes in code. There are no model files.
- **Mood:** current underground rap and fashion culture, as a look only: oversized silhouette, shades, black and chrome with one loud colour.
- **Rule:** no real artists, songs, brand names or logos, and nothing copied from other games. He invents his own brand name and logo. The school asks him to credit everything external.
- Keep the scope tiny. He asked about real 3D models and animation. We agreed on cubes and `sinf`, because he can explain those.

## 6. Project set-up

- x64, C++17. Open `CatchGame.sln`. The project picks its toolset by Visual Studio version (`GameToolset` in `CatchGame.vcxproj`): v143 on VS 2022, v145 on VS 2026. Do not let VS "retarget" it.
- Otto's PC has **VS 2026 Community** (`C:\Program Files\Microsoft Visual Studio\18\Community`) with the Windows SDK, not VS 2022. His Windows account `isola` is **not an admin**, so installing VS parts needs the admin account's approval.
- `git` is not on PATH. Use GitHub Desktop's copy: `%LOCALAPPDATA%\GitHubDesktop\app-<version>\resources\app\git\cmd\git.exe`. Pushing from the shell fails (no login), so Otto pushes with GitHub Desktop.
- `src/main.cpp` holds the whole game.
- `libs/raylib/` holds raylib 6.2 (official `raylib-6.2_win64_msvc16.zip` from the raylib GitHub releases): `include/`, `lib/raylibdll.lib`, `bin/raylib.dll`, `LICENSE.txt`. It is linked as a DLL (`USE_LIBTYPE_SHARED` is defined), and a post-build step copies `raylib.dll` next to the game.
- Output goes to `build/<Configuration>/` (ignored by git).
- `old/` and the tags `v1-lantern` and `v2-lantern` are two earlier SFML versions of a different game. They are reference only. Leave `old/`, `.git`, `build/`, `.vs/`, `share/` and this file out of the submission ZIP.
- Build check from a shell:
  `"C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" CatchGame.sln -p:Configuration=Debug -p:Platform=x64 -nologo -v:m`
  and the same with `Release`. If the link step fails with "cannot open CatchGame.exe", the game is still running.
- GitHub: `https://github.com/riceinchicken/drop-day` (**Private**; keep it private).

## 7. Save point routine

When Otto says a Level works:

1. Check the file on disk matches what he pasted.
2. Tidy spacing only. Read the whole `git diff`.
3. Build Debug and Release with no warnings.
4. Commit with a message like `v3 Level 7: the camera follows the player`. Then ask Otto to push with GitHub Desktop.
5. Update "Where we are" below.
6. Give the answer to the last mini-boss in one or two sentences, then the next Level.

## 8. Where we are

Last update: 2026-12-04.

**Note on history.** Levels 11 to 25 were made on 2026-12-03 and 2026-12-04 in sessions that did not update this file. The list below for those Levels comes from the commit messages and the code, not from notes about how they were taught. On 2026-12-04 Otto's PC copy and GitHub had different histories. GitHub's `main` was kept. The old PC copy is on the branch `backup/local-main-2026-12-04`.

**Done (version 3)**
1. Window and game loop, with named window constants.
2. Camera, floor and the first cube.
3. Player position in a variable, moved with the arrow keys and delta time.
4. `MovePlayer` function (position passed with `&`) and the four edge checks.
5. A falling box: `ResetBox` and `UpdateBox`.
6. The box's shadow, `CheckCatch` (distance between box and player) and the score on screen.
7. `FollowPlayer`: the camera follows the player with `CAMERA_OFFSET`.
8. `DrawPlayer`: a character made of cubes (legs, body, head, shades).
9. The goofy run: a run clock, and `sinf` for the leg swing and the wobble.
10. Arms, the stack of caught boxes (a `for` loop), and the lean (`LEAN_PER_BOX`, capped at `LEAN_MAX`). Then `score` was renamed to `carried`.
11. The shop: walk to `SHOP_PLACE` to sell the carried boxes for `money` (`CheckSell`).
12. A round character from spheres and capsules (`DrawSphere`, `DrawCapsule`).
13. Every falling box is a shoe: `struct Shoe` (name, colour, price), the `SHOE_MODELS` list and `PickShoe`.
14. He turns to face the way he runs (`UpdateFacing`, `atan2f`).
15. Same speed in all directions (`ReadDirection` with `Vector3Normalize`).
16. The stack remembers each shoe: `std::vector<Shoe> carried`, each stack box in its shoe's colour.
17. Momentum: `velocity`, `UpdateVelocity` with acceleration and friction (`Vector3MoveTowards`).
18. Sprint with left Shift (`ReadSpeed`).
19. Dust when sprinting: `struct Puff`, `std::vector<Puff> puffs`, `AddDust`, `UpdateDust`, `DrawDust`.
20. Grey skid smoke when he stops fast.
21. Misses (`MAX_MISSES`) and game over.
22. Restart with R (`ResetGame`).
23. Centred game over texts (`DrawCentered` with `MeasureText`).
24. The falling shoe's name and price on screen.
25. Boxes fall faster with every catch (`fallSpeed`, `BOX_SPEED_UP`, capped at `BOX_MAX_SPEED`).
26. Typed by Otto with Claude's hints (2026-12-04): two new shoes (Karhu, Futures). He found the bug that the hand-typed `SHOE_MODEL_COUNT` hid the 7th shoe, then turned `SHOE_MODELS` into a `std::vector<Shoe>` and used `.size()` in `PickShoe`. Mini-boss answered: with `.size()` you never have to change the number yourself.
27. Typed by Otto with Claude's hints (2026-12-04): a start screen. `bool started` in State, Enter starts the game (checked at the top of the loop with the other input, moved there after two hints), gameplay and HUD run only when `started && !gameOver`, and a bouncing title (`sinf(GetTime())`, the bonus quest) drawn with `DrawCentered`. Claude renamed his `TITLE_Y2` / `TITLE_SIZE2` constants at the save point. Mini-boss answered: the box doesn't fall on the title screen because the update `if` only runs when `started` is true.
28. Typed by Otto with Claude's hints (2026-12-04): how-to-play lines on the start screen. His own tips in `const std::vector<const char*> HOW_TO_PLAY`, drawn with a `for` loop (`HOWTO_Y + i * HOWTO_GAP`) and `DrawCentered`. Bug he hit: a missing `,` glued two tips into one line that ran off the screen (C++ joins string literals that sit next to each other). Good "difficult bug" story. Mini-boss answered: the loop means you don't write `DrawCentered` for every line, and a new tip needs no new code.

The school's example entry (catcher, falling objects, catch detection, score, misses, game over, restart) is now covered. `Shoe` and `Puff` with `std::vector` are the meaningful structs and collections.

**Open points seen in the code on 2026-12-04** (bring up as hints, one at a time, not all at once)
- **Real names in `SHOE_MODELS`.** Some shoe names point at real brands, products or artists (for example "YE BAPESTA", "Tabi", "Karhu"). Section 5 says: no real artists, brand names or logos. On 2026-12-04 Otto first said it doesn't matter because he isn't releasing the game. Claude explained that BUas reviewers read it and that "ownership" is judged. Otto chose to **change the names later**. Bring it up again only before handing in, not every Level.
- Loose numbers in `main`: the shadow's `16`, and the `DrawText` places and sizes (`20, 20, 40`, `70`, `120`). They should become named constants.
- `UpdateDust` removes at most one old puff per frame.
- The drawing lines still sit in `main` ("not my job").
- Ask Otto whether he can still explain Levels 11 to 25, line by line. The interview is about his own code.

**Next**
Pick Level 29 with Otto from the ideas below or the open points above.

**Ideas for later levels** (pick with Otto, one at a time)
- A miss makes him drop the stack.
- Fake boxes in another colour that cost money.
- Move the drawing lines out of `main` into functions ("not my job").
- His own brand name on the title and a logo built from cubes.
- Pieces of clothing that appear as the money grows.
**Before handing in**
- A few "why" comments written by Otto.
- `readme.txt` written by Otto in English (name, how to play, keys, credits for raylib, how AI was used).
- Interview practice on his own code with the questions in section 2.
- The ZIP test: extract to a new folder, build Debug and Release.
- The PowerPoint from the portal's template. His Unity team game can go in the portfolio slides.
- Ask Otto for the deadline and whether he has the template.
