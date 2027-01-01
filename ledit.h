//I'm going to do the comments for this on the edit.lua copy to check there if you want to read them.

const char* leditCode = R"LEDIT(local lines = {}
local changed = false
print(">>>>>>> LEdit V0.1 <<<<<<<")
print("Type .help for a list of commands.")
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
function nameCheck(name)
    return name:match("^[%w_-]+$")
end
function show()
    for number, item in ipairs(lines) do
        print(number,">", item)
    end
end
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
function open()
    print("Please enter file name: ")
    local fileName = io.read()
    if nameCheck(fileName) then
        print("Please enter file type (.txt or .lua): ")
        fileType = io.read()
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
