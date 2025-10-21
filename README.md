# vMix Custom Video Player (C++)

A lightweight, high-performance C++ video player designed to handle vMix-exported AVI files with precise, frame-by-frame navigation. This player uses OpenCV for video processing and CMake for building.

## Features

* *Playback:* Play, pause, and scrub through video files.
* *Frame-by-Frame Control:* Navigate one frame at a time, both forward and backward, using the keyboard.
* *UI Controls:* Includes a trackbar for fast seeking and keyboard shortcuts for playback.
* *High-FPS Ready:* Capable of handling high-framerate videos (e.g., 200 FPS) exported from vMix.

## Library Dependencies

This project relies on the following tools and libraries:

* **[CMake](https://cmake.org/)**: (Version 3.10+) The build system generator used to configure and build the project.
* **[Visual Studio 2019/2022](https://visualstudio.microsoft.com/)**: Required for the C++ compiler (MSVC) and build tools.
    * You must install the *"Desktop development with C++"* workload.
* **[OpenCV](https://opencv.org/)**: (Version 4.x) The core library used for video file I/O, decoding, and displaying frames.
* **[vcpkg](https://vcpkg.io/)**: (Recommended) The package manager used to install and manage the OpenCV dependency.

## Setup & Build Instructions (Visual Studio)

This guide uses the *vcpkg* package manager for the easiest and most reliable setup.

### Step 1: Install Dependencies

1.  *Install Visual Studio 2022*:
    * Download the [Visual Studio Installer](https://visualstudio.microsoft.com/downloads/).
    * During installation, select the *"Desktop development with C++"* workload.

2.  *Install vcpkg*:
    * Open a new PowerShell terminal.
    * Clone the vcpkg repository to a simple path (e.g., C:\vcpkg).
        powershell
        git clone [https://github.com/microsoft/vcpkg.git](https://github.com/microsoft/vcpkg.git) C:\vcpkg
        cd C:\vcpkg
        .\bootstrap-vcpkg.bat
        

3.  *Install OpenCV via vcpkg*:
    * In the same PowerShell terminal, run the following command. *Note:* This will take a long time (30-60+ minutes) as it compiles OpenCV from scratch.
        powershell
        .\vcpkg.exe install opencv4
        

4.  *Integrate vcpkg with Visual Studio*:
    * This is a one-time command that tells Visual Studio to automatically find libraries installed by vcpkg.
        powershell
        .\vcpkg.exe integrate install
        

### Step 2: Build the Project in Visual Studio

1.  *Open Project*:
    * Start Visual Studio.
    * On the start screen, click *"Open a local folder"*.
    * Navigate to and select the root folder of this project (the one containing CMakeLists.txt).

2.  *Wait for CMake*:
    * Visual Studio will automatically detect CMakeLists.txt and configure the project.
    * You can watch the progress in the "Output" window (select "CMake" from the dropdown).
    * When it's done, it will say CMake generation finished.

3.  *Build the Executable*:
    * From the top menu, go to *Build -> Build All*.
    * This compiles the code and creates VideoPlayer.exe in a subfolder (e.g., build\Debug).

## How to Run the Application (from CMD)

The executable must be run from a command-line terminal (like Command Prompt or PowerShell) because it requires the path to your video file as an argument.

1.  *Open Command Prompt (CMD)*:
    * Press the *Start* button, type cmd, and press *Enter*.

2.  *Navigate to the Build Directory*:
    * Change the directory to where your VideoPlayer.exe was created. This is typically inside your project folder under build\Debug or out\build\<config-name>.
    * Tip: You can right-click the VideoPlayer.exe in Visual Studio's Solution Explorer and select "Open in Terminal".

    cmd
    :: Example path, yours will be different
    cd C:\path-to-your-project\build\Debug
    

3.  *Run the Executable*:
    * Type the program's name, followed by a space, followed by the path to your video file.
    * *Important:* If your video file path contains spaces, wrap it in double quotes (").

    *Syntax:*
    cmd
    VideoPlayer.exe "C:\path\to\your\video.avi"
    

    *Example:*
    cmd
    VideoPlayer.exe "D:\vMix Recordings\my_200fps_test.avi"
    

    A new window will open displaying your video.

## Player Controls

* *Spacebar*: Play / Pause
* *d or . (dot)*: Next Frame (while paused)
* *a or , (comma)*: Previous Frame (while paused)
* *Trackbar*: Click or drag to seek to any frame
* *q or ESC*: Quit the application
