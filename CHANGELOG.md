1.0 
- Same posiblilities as pure sdl2 version

1.01
- File explorer improvements
- Better text rendering from right
- Better hovering of selected element in file explorer
- More object orientet set of rectangles
- Faster and simpler alpha rendering

1.02
- Texture nullability check when rendering
- Experimental agressive rendering about 3 times faster for render copy
- Camera focus function

1.03
- New font loading option allowing to load any ttf into png and json
- Simpler and about 20 % faster circle rendering
- New clipping options (useful in some interface rendering)
- Camera enable/disable functions
- Draw Line Renderer Function
- Cleaner ClickBoxList
- Flipping in Ex functions

1.04
- 4 Times faster rendering in debug
- About 15 % faster rendering in realse
- Options for centered text rendering only on X or Y axis
- Improved and much faster experimental flat rendering (still unstable)
- Experimental function for creating temporary font directly from ttf
- Option to Set Base Font for UI
- Function to get all textures and fonts from Texture Manager and UI
- New function for easier mouse pos retrieval

1.05
- Animations are simpler to make and faster and no longer use keys just pointers
- Option to render raw text with UI class
- Z layer rendering for ui (toogle)
- More friendly ui elements managment
- Faster any button removal
- Faster ui element creation
- Altreantive element creation
- ClickBoxList Rework it is now UIList and can store also Button or TextBox
- Faster Compilation

1.06
- New renderer function for rendering modern curved ui elements
- UI now only use scancode
- UI can now create rounded buttons
- SoundMan now can load sound with depp load recursive function
- SoundMan can now play stereo sound and raw sounds
- Simple class UI Section for better big ui managment

1.07
- Simpler Scene Manager Interface
- Experimental Render Copy Should should be safe in all OpenGL versions
- Any RenderEx function render is much better quaility
- Rounded buttons now support border rendering (also rounded)
- Agresive Render Copy is about 20 percent faster
- Render Copy AS function same as rendercopy but uses diffrent shader
- UI now uses build in MT::Color and MT::ColorA

1.08
- Added New Set of universal rendering functions they are slower than normal ones but never change shader
	what makes them much faster when someting is rendered using different functions
- Upr is now about 10 % faster
- UI and font now use upr for rendering
- Small UI Speed Improvements
- Sound man can now return full sounds list
- UI can now dump elements to json
- Ui can now load elements from json
- Added light wrapper for std::chrono in addons

1.09
- File Explorer srolling speed is now adjustable and base is now 2 times faster
- File Explorer can accept vector of supported formats as parameter
- UI section now supports PopUpBoxes
- Loading json now return UI Section so you can easly get reference to what was loaded
- About 15 % faster render Rectangle
- Sound man code is cleaner and allows setting volumes for individual plays
- Removed memory leak when loading textures
- Texture Manager allows for refreshing textures (it does not change existing ones if png has changed) only if it 
was removed or the new one was added to folder
- New UI function ConsumeIFExist(name) that finally allows for safe status retrieval
- Button->setName() has been removed since it was unsafe now you need to use safe ui->renameElem()
- Faster euclideanDistance calculation
- Agressive render copy is now about 30 % faster
- Agressive rnder copy renamed to FlatRenderCopy and is no longer marked as unstable and experimental
- Flat renderCopy is now even faster aby out 15 %
- SoundMan can refresh sounds just like Texture Manager

1.10
- New tool Path Maker make for simple and fast custom path creation
- Retiveing elemnts from UI is 2 times faster
- Removing ui elements is safer and no longer requires element type
- New UI Helper container TagUISection designed to vastly simplyfy managing large interfaces
- UPR shader is a bit simpler
- New functions for renering borders in one go without (hopefully) any bugs
- UPR versions or that functions
- Rendring border in UI is no longer breaks with full 0 alpha button color
- RenderCopyRoundedRect renamed to RenderCopyRounded
- SetBorderRGB renamed to SetBorderColor
- Border Rendering now supports alpha chanel
- UI Elements font and border now supports alpha
- Pathmaker now allows for compressing first empty point , last empty point or all empty points

1.11
- Click boxes checking reworked they are now checked from the last one to the first one (The same way they are rendered)
- UI now has setting section you can decide if
	- Click boxes checking will be stopped at the newest one
	- Click boxes will be activated at putting the mouse button down or up (Before it was only up)
- Fixed ui json dumping and loading
- Small TextBox Rework it can now show if it is the one in focus and max length of text can be set up
- Ui stores all elements in one container this guarantess that all elements are rendered in correct order for example clickBoxes are no longer always above buttons
- UI can now be set up to hover only top most element
- Textures now store they last write date
- Reloading textures in Texture Manager now also puts them to they newset state on PC
- Colors can be initialized with enum
- CreateTempFont from TTF repaired and should be used as de facto standard instead of create font
- HasTag function for TagUiSection
- File explorer and Path Maker also use ttf fonts
- TTFFont creation supports LocalTexMan
- UI now provides full support for layers
- Createtemp TTF font is less strict with its errors

1.12
- TexMan now generates default texture (Classic Missing Texture Texture) and return it instead of nullptr in GetTex
- GetTex now has flag (Defaulted to false) if it should return nullptr instead of deafault texture if texture is missing
- Remove Invalid is defaulted to true in refresh textures
- Build system changed to Cmake
- Scene Man is now based on smart pointers
- File explorer now allows for easy reset of selected path
- Few bug fixes in path maker
- Text Render Type and Render Type now uses Enums

1.13
- New UI Element Slider
- Base text render type is centered
- CrateTempFontFromTTF can now generate much larger font sizes
- File Explorer now allows for custom extension textures configuration
- Base text render type is once again left up corner
- New function for detecting RotatedRect->Rect collision 
- Correct const and noexept functions definitions for Rectangles and MapPos
- File explorer now shows currentPath
- FlatRenderCopy now works fine with default texture 
- More modern animations design

1.14
- New render function that allows mixing 2 tesxtures together "RenderMaskedOverlay"
- Mixing functions work on atlases
- Animations can now be split into multiple ones from one texture
- Animations now accept direct cords vector
- Spelling mistakes fixes

1.15
- MT::TextureToSurface to surface function
- Create Atlas Function for Texture Manager
- CreateLayered UI elements functions names has been shortened
- Safer function to retrieve ui elements if they do not need to be casted to derivered type
- Atlas returns rectangles map instead of vector
- Renaming ui elements return false when element with new name already exists
- UI List has been improved
- Each ui layer supports its own clipping size
- All UI Enums are now also enums in elements itself so no longer need to be casted
- Button renamed to Label


2.00
- Entire rendering pipeline has been redesigned
	- Most functions are over 3 times faster in release and 5 times faster in debug
	- New function render double overlay what can merge 2 textures with 2 sourceRectangles
	- Faster same type rectangles collision
	- Draw Line supports UPR
	
2.01
- Larger texture atlas error margin
- Minor TexMan fixes
- Tag section can return all existing tags for iteration
- Better rounded rectangles rendering

2.02
- Exprerimental custom shader implementation
- SDL Window Wrapper MT::window
- MT::Atlas creation is about 8 times faster and much more flexible


2.03
- New optional logger class
- RenderCopyEx and RenderCopyFiltered without sourceRectangle and when texture is nullptr will no longer cause seg fault
- All rendering functions are now inlined (Performance boost by about 30 %) 
- Minor rendering functions fixes
- Nullptr check when playing sounds
- Rounded border now has custom rounding size like rounded rectangle
- Logger prefixes can now be modified
- MapPos has been inlined
- Rand Int is using xor shift instead of Rand
- Srand will no longer work you need to use MT::SetSeed
- A lot of micro optimalizations in addons and Camera
- Render copy rounded texture orientation fix

2.04
- Ex render function can now have any rotation center
- Dependecies update
- Logger consumes much less cpu in its own thread
- New rendering function render shape
- Sound manager now supports music (mp3, ogg)

2.05
- Basic framebuffer support
- Faster renderer resizing
- Loading Textures allow to choose linear, or nearest filter
- Most getters and setters from ui elements has been removed (most variables are now public)
- GetButton renamed to GetLabel

2.06
- New rendering function for advanced 2D shadows
- Upr version for advanced shadows
- Camera interace and math has been improved
- Improved UiElemBase infrastructure
- Removed "Basics.h" and "Basics.cpp" file and contents
- Build in rectangle-point collision
- Fixed bug where hidden ui elements were checked for interaction
- Added new version of "Basics.h"
- Renderer can be constructed without calling "Start" function

2.07
- Simplified Text Rendering and naming conventions
- Loading Single Texture is now safer and will return base texture if failed not black box
- Ui Elements can have anonymous name when name parameter is empty at creation
- Logger is now fully integrated into framework
- You can now set up minimum log message level

2.08
- Internal state managment in main loop has been vastly simplified.
- Frame counter has been split to logic and frame count 
- Frame delay can now be set up manually from global namespace
- Rendering is much faster when frequenty changing textures or shaders
- Updating textures based on write time no longer invalidates pointers
- Remove flag when reloading textures is now false by default
- Passing colors to rendering pipeline takes less memory
- Texture now hols alpha as unsigned char instead of float
- Sliders stick to the mouse when LMB is still pressed
- ui->DeleteElement(Elem*&) overload
- You can get information if animation is finisched by calling anim.isFinished()
- VSync is now turned off by default
- Fonts no longer have minimal width of 2048 px
- ui->resize new function that can scale entire ui