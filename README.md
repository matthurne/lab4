# History
This program originated as a lab assignment for Dr. Gene Chase's Fall 2005 CSC 487 course at Messiah College.

# Data Files
* `bin/scenes/house.xml`

In addition, several files which contain sample parameter values that may be piped to the program via standard input are found in `bin/parameters`.

# Required Libraries
* `bin/jpeg.dll`
* `bin/libpng13.dll`
* `bin/SDL.dll`
* `bin/SDL image.dll`
* `bin/zlib1.dll`
* `gtkmm-runtime-2.6.2-1.exe` — this is a library runtime installer
* `gtk-win32-2.6.10-rc1.exe` — this is a library runtime installer

The `.dll` files should operate properly where they are located (i.e. they do not need to be copied to another location). The library runtime
installers should be run before the program.

# Usage
The program should be executed from the command line. The XML scene description file should be given as a command-line parameter. For example:

```
$ lab4 house.xml
```

would draw the scene described in the file `house.xml`. The program immediately prompts for parameters to rotate the scene around an arbitary
axis and position the camera. Then the scene is rendered with the input parameters. The scene automatically rotates around the axis given,
starting from the initial angle and increasing that angle at a constant rate. To pause the rotation, press the spacebar. To resume the rotation
after it has been paused, press the spacebar again.

# Sample Execution
Here is an example of running the program:

```
$ ./lab4 scenes/house.xml
Enter scene rotation vector (x1 y1 z1):  55 55 -92.5
Enter scene rotation vector (x2 y2 z2):  56 56.5 -92.5
Enter scene rotation angle (in degrees): 15
Enter camera’s initial position (x y z): 55 55 300
Enter camera’s initial look-at point (x y z): 55 55 -92.5 Enter camera’s initial up vector (x y z): 0 1 0
```

Produces the following output:

![image](https://github.com/matthurne/lab4/assets/677354/a7531268-e0fc-4a48-8c14-d47fdc68a0f8)

