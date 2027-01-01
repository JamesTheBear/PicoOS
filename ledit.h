//I'm going to do the comments for this on the edit.lua copy to check there if you want to read them.
const char* leditCode = R"LEDIT(-- Here it creates an empty array which is how we will store all of the text in the document.
local lines = {}
-- Next, it creates a variable called changed - this is to track whether there are unsaved changes to avoid losing work.
local changed = false
print(">>>>>>> LEdit V0.1 <<<<<<<")
print("Type .help for a list of commands.")
-- If a file gets opened, we need to take all of the information from that file and store it locally in the app.
-- This adds it to a table, the one made earlier. Then we close the file access.
function openFile(x)
    if x then
        lines = {}
        for text in x:lines() do
            table.insert(lines,text)
        end
        x:close()
        changed = false
    else
        print("File not found")
    end
end
function help()
    print("Welcome to LEdit V0.1. PicoOS' simple text editor.")
    print("Commands:")
    print(".show   <   Prints the whole file.")
    print(".open   <   Opens an existing file.")
    print(".edit   <   Edits an existing line.")
    print(".save   <   Saves the file.")
    print(".delete <   Deletes an existing line.")
    print(".quit   <   Quits the LEdit app.")
end
-- This accesses file, writes all of the lines stored in the table/array to the document for it to then save.
-- In essence, every time a file gets changed, it will overwrite the entire file.
-- This will also swap the changed bool as there won't be any more unsaved changes.
function saveFile(path)
    local file = io.open(path, "w")
    if file then
        for number, item in ipairs(lines) do
            file:write(item.."\n")
        end
        file:close()
        print("File Saved")
        changed = false
    else
        print("Couldn't save the file.")
    end
end
-- The below is for saving a file. It will take the file name and file type, which determines where the file is saved.
-- It will then pass to saveFile which will write the lines from the table/array and write to the file and save them.
-- As PicoOS only allows for .txt or .lua file types, I added protection in case someone tries to save a different file type.
function save()
    print("Enter the file name: ")
    io.write("")
    local name = io.read()
    if nameCheck(name) then
        print("Select file type (.txt or .lua): ")
        io.write("> ")
        local fileType = io.read()
        if fileType == ".txt" then
            saveFile("disk/files/"..name..".txt")
        elseif fileType == ".lua" then
            saveFile("disk/apps/"..name..".lua")
        else
            print("File type not recognised. Please try again.")
        end
    else
        print("Only letters, numbers, - or _ are allowed.")
    end
end
-- This just checks that all of the characters are non-special. In short it means:
-- ^ from the start of the string
-- [] match any characters between these points
-- %w if each char is a-z, A-Z or 0-9
-- _- or if each char is - or _
-- + one or more character is present (empty strings will fail)
-- $ to the end of the string
function nameCheck(name)
    return name:match("^[%w_-]+$")
end
-- This function just displays the text in the document. Line by line.
function show()
    for number, item in ipairs(lines) do
        print(number,">", item)
    end
end
-- This function is used to edit a line on the document. It will ask for a line number, check it exists then will display the existing line.
-- The user then writes the replacement line. It will then replace that entry on the table/array.
function edit()
    print("Enter line: ")
    print("lines 1 - "..#lines..". Press enter to cancel.")
    local line = tonumber(io.read())
    if (line == nil) then
        return
    end
    if (line and lines[line]) then
        print(lines[line])
        local newLine = io.read()
        if (newLine ~= "") then
            lines[line] = newLine
            changed = true
        end
    else
        print("Line does not exist.")
        return edit()
    end
end
-- This function is used to delete a line from a document. It will ask for the line number and then will display the entered line.
-- Then it will ask for confirmation.
function delete()
    print("Enter line: ")
    print("lines 1 - "..#lines..". Press enter to cancel.")
    local line = tonumber(io.read())
    if (line == nil) then
        return
    end
    if (line and lines[line]) then
        print(lines[line])
        print("Are you sure you want to delete this line? y/n")
        local delLine = io.read()
        if (delLine == "y") then
            table.remove(lines,line)
            changed = true
        end
    else
        print("Line does not exist.")
        return delete()
    end
end
-- This function opens an existing file. You enter the file name, then the extension and it will pass it to the openFile function from earlier.
function open()
    print("Please enter file name: ")
    local fileName = io.read()
    if nameCheck(fileName) then
        print("Please enter file type (.txt or .lua): ")
        local fileType = io.read()
        if fileType == ".txt" then
            local file = io.open("disk/files/"..fileName..".txt",'r')
            openFile(file)
        elseif fileType == ".lua" then
            local file = io.open("disk/apps/"..fileName..".lua","r")
            openFile(file)
        else
            print("File type not recognised. Please try again.")
        end
    else
        print("Only letters, numbers, - or _ are allowed.")
    end
end
-- This is just for the user to quit the app. It will use the changed bool to verify if there is unsaved work and warn the user first.
function quit()
    if (changed == false) then
        return true
    elseif (changed == true) then
        print("Unsaved work. Quit anyway? y/n")
        local answer = io.read()
        if (answer == "y") then
            return true
        else
            return false
        end
    end
end

-- This is the main program loop. It just takes entries and adds them to the table/array if it doesn't recognise one of the commands.
while true do
    io.write("> ")
    local entry = io.read()
    if entry == ".quit" then
        if(quit()) then
            break
        end
    elseif entry == ".help" then
        help()
    elseif entry == ".show" then
        show()
    elseif entry == ".edit" then
        edit()
    elseif entry == ".delete" then
        delete()
    elseif entry == ".open" then
        open()
    elseif entry == ".save" then
        save()
    elseif entry:sub(1,1) == "." then
        print("Unknown command. Type .help for help.")
    else
        table.insert(lines,entry)
        changed = true
    end
end)LEDIT";
