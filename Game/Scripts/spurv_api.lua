---@meta
---Engine functions every script can call. Written by Spurv at startup, edits are overwritten.
spurv = {}

--- Logs a message. Can include variables
--- @param message to log
 function spurv.Log(message) end 

--- Gets the position of entity belonging to id
--- @param id integer entity to move
--- @return position on x,
--- @return position on y,
--- @return position on z
 function spurv.GetPosition(id) end 

--- Sets the position of entity belonging to id
--- @param id integer entity to move
--- @param position on x,
--- @param position on y,
--- @param position on z
 function spurv.SetPosition(id, x, y, z) end 

--- Destroys entity belonging to id
--- @param id integer entity to move
 function spurv.Destroy(id) end 
