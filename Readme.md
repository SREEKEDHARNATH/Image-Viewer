# Image Viewer

## Description

This is a image viewer inspired by feh utility with a bunch of features thats why this readme is this long. This only supports png and jpg.

## Features

* Window size as image
* Zoom
* Ability to move picture
* Ability to make it borderless or fullscreen
* Ability to centre the image
* Cursor gets switched when it hovers image
* Colours on error or warnings
* Multi images support.
* Ability to resize windows.
* Zoom(or zommfactor) is shown as text
* Hand drawn image for bg when a image is opened.
* It goes to your screen resolution at first so if you dont want it just make it smaller.

## How to install

* Download the appimage
```
wget "https://github.com/SREEKEDHARNATH/Image-Viewer/releases/download/v1.0/Image-Viewer.AppImage"
```
* Chmod it
```
chmod +x Image-Viewer.AppImage
```
* Run it
```
./Image-Viewer.AppImage
```
* Clean up
```
rm Image-Viewer.AppImage
```

## How to run it

* Pass the image path to program when running it.
* You can pass any amount of image path and it will open that much.
* Pass this to make it support for png's only.
```
-pngonly
```
* Pass this to make it support for jpg's only
```
-jpgonly
```
* Sometimes warnings are shown saying resolution is bigger than scrren to silence it pass
```
-nowarn
```
* And if you pass pngonly, jpgonly wont work and pass it first same for -nowarn as if you dont the first images before the flag will be done as normal without applying these flags.
* And it is best to run it in terminal so you can see the colour it triggers only on error and warnings.

## To do

* Make a file picker or make it easy to open files.
* Support wild cards so you can open a lot of images at once.
* And make it perfect.

#### Warning

Not as complete or perfect as feh.

And support with wsl is not confirmed so its best to use it in vm or natively.

An make sure to use a terminal which supports ansi codes like konsole or more.

And make sure to have a latest distro due to mine glibc version is higher as updated.

## Tech Stack

* Language:- C++ 20(as format library is used).
* Framework:- SDL2.
* Os:- Linux.

## How to compile it from source

Make Sure You have 
[git](https://git-scm.com/install/linux)
 and cmake installed.

* Clone [Repo](https://github.com/SREEKEDHARNATH/Image-Viewer)
```
git clone https://github.com/SREEKEDHARNATH/Image-Viewer
```
* Go Into it.
```
cd Image-Viewer
```
* Make The Build Folder
```
mkdir build && cmake -B build
```
* Compile it
```
cmake --build build
```
* Go to build folder
```
cd build
```
* Run it
```
./p
```

## Key shortcuts

* Press up to zoom in.
* Press Down zoom out.
* Press Right or pg up to go to the next image.
* Press Left or pg down to go to the previous image.
* Press Home to go to first image.
* Press End to go to last image.
* Press 1-9 to go to the picture.
* Press b to make it borderless or vice versa.
* Press f to make it fullscreen or vice versa
* Press r to reset zoom.
* Press c to centre image(This may not work with cetain times).
* Press ctrl + q or f4 or escape to quit.

## Mouse comtrols

* Scroll up(maybe vice versa forgot which way) to zoom in.
* Scroll down to zoom out.
* Press shift + right click to go to next image.
* Press shift + left click to go to previous image.
* Middle click tp reset zoom.
* Drag a image to move it.

### Ai Declaration

Only used it to get ansi codes. So its really not ai coding.

### Credits

To Feh as its inspiration.

All assets are handrawn.