## Project Description and goals ##

# initial concept #
A replica of the GGST / BlazBlue arcsys compass to show the inputs from a controller in real time
# intended use #
as a tool to help with identifying inputs during recorded gameplay and streams of tournaments where the input display is normally turned off

# what has been done already #
a compass style display built on a graph with animated transitions, display of current input, previous inputs fading out to see what the motion looked like
input history scroller with a frame time display to mimic the one already present in most games

# what I want to do from here #
make the compass respond to action buttons by rendering a circle with a button texture fading instead of solid color on press transforming into the solid circle to prevent disappearing input display. resizeable and draggable interface elements, the interface normally does not respond to mouse input so rearranging the components should not be an issue, and will help with usability as a stream overlay, ability to make components invisible in case someone wants a more minimal version, remembering the layout and config input by the user, ability to make a configuration that suits any game they might be playing using a config file loaded on startup, included in that the ability to change colors of UI components

## notes from this project ##
1. I need to learn how to properly use and configure CMake and what the rendering pipeline looks like for linux x11 and wayland
## resizing logic and considerations ##
1. resize mode activated with a keybinding
2. using the text rectangle bounds example as a baseline
3. each separate element of the ui has it's own container to live in
4. the size and parameters of objects are governed by the size of the container
5. Compass:
    1. x:y aspect ratio locked to be a square
6. available buttons display (not implemented yet) as it's own element rather than part of the compass
7. history scroller x:y ratio not locked but requires space for at least 1 item (dynamic scale factor for textures)
8. option to export current layout and display options (set from the in app menu) to a config.json (append?)
transparency locked behind GPU settings as per ** https://github.com/raysan5/raylib/issues/5999 **

## json parsing and storing the config ##
1. using this ** https://github.com/nlohmann/json **
2. all the values that normally get pulled from constants.hpp and could be modified during runtime should instead get pulled from the config file
3. split for all containers ? header:option:value ?
4. hot reload option, color pickers in the menu, ability to control this either from inside the app
5. or make an api and have a web config interface (probably stupid tho)
6. export import buttons

