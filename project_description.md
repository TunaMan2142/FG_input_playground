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
