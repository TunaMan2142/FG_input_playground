Fighting game input Display/Overlay

this project has as a goal to make a visual app that tracks input from a game controller and maps the input onto an 8-way compass, sort of like in GGST, and produces a line by line output (MBTL) of input directions and buttons pressed in a time frame, if the inputs do not change within a frame (1/60 s) then the output line should denote how many frames that input spanned just like in mbtl.

the second part of this projet after implementing the input history buffer and display is to provide a fuctionality of practicing a combo input, the initial idea is: implement it in a way where the user can load a custom sequence of moves, check the game they're playing and the app adjusts it's input restrictions and timings to match that of the game chosen, upon successfuly landing the correct inputs the segments corresponding to them will light up, if the input is wrong r does not satisfy timing criteria the whole bar should briefely flash red and then unlight the lit segments, would be nice if this had the ability to display over the game like the type lumina frame meter does, will have to look into it.

the final part is something like the SF6 Hadou pizza minigame where you have to do a motion input corresponding to a move you see on screen, pipeline would be: pull image off mizuumi -> show the image on screen with a timer that changes color the less it has -> wait for a proper (for the game's standards input and if correct display a success message, if wrong put the move at the end of the queue and try again later) -> cycle through all the registered character moves until all are answered correctly.

the problems I immediately see:
most tools of this family run on a basis of reading the game value for player state to dtermine whether the user's input is valid in the expected input string, while this could easily be offset by having specific timing windows for each mid input space [ 2C >(3f)> 2B >(5f)> 5C ] kind of deal where the input is chill as long as it meets the standards for timing, that would require having a tree structure of system mechanic values and chaarcter specific values for each character in a game, that's a bit too much manual work when I can just boot up the game and practice in there.
other thing I might consider is forking the current MBTL improvement mod and implementing this feature to then request a merge into main for the custom combo tool, I'm way too inexperienced for that tho.
without having any indicator for a successful move outside of time (frames) it's hard to know if something like a cancel or whiff happened prperly.
I ultimately think the option for the custom combo trials should build on top of the improvement mod and not be a standalone thing.

Back to the input reader console:
    features I want:
        1. an 8 way compass connected by lines that light up when an input passes through (see GGST)
        2. a column display of last inputs read by the tool (see any fighting game)
        3. an ability to have a custom string of erquired inputs to sequentially clear (with loop option)
        BONUS: an ability to pull the custom strings off a website (not needed)
        hi
