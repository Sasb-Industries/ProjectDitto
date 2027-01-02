# Buildings every town shares. 'put' them with the top row one above Crystal's building (it overhangs).
# The door is where Crystal has it: second column, last row.
stamp center
+art:center@0,0/o +art:center@1,0/o +art:center@2,0/o +art:center@3,0/o
+art:center@0,1 +art:center@1,1 +art:center@2,1 +art:center@3,1
+art:center@0,2 +art:center@1,2 +art:center@2,2 +art:center@3,2
+art:center@0,3 +art:center@1,3 +art:center@2,3 +art:center@3,3
+art:center@0,4 +art:center@1,4 +art:center@2,4 +art:center@3,4

stamp mart
+art:mart@0,1 +art:mart@1,1 +art:mart@2,1 +art:mart@3,1
+art:mart@0,2 +art:mart@1,2 +art:mart@2,2 +art:mart@3,2
+art:mart@0,3 +art:mart@1,3 +art:mart@2,3 +art:mart@3,3
+art:mart@0,4 +art:mart@1,4 +art:mart@2,4 +art:mart@3,4

# Gatehouse, as at FireRed's Route 6: 4x4 with the door in column 2; gate2 is its lower half, for a gate at a map's top edge
stamp gate
G:044 G:045 G:045 G:046
G:04C G:04D G:04D G:04E
G:054 G:067 G:055 G:056
G:064 G:03D G:065 G:066

stamp gate2
G:054 G:067 G:055 G:056
G:064 G:03D G:065 G:066

# A gatehouse one walks through sideways: 'put' it one row above the building, its porches (houses.inc) beside it
stamp gate_side
+G:044/o +G:045/o +G:045/o +G:046/o
G:04C G:04D G:04D G:04E
G:183 G:184 G:184 G:185
G:1B6 G:1B5 G:1B5 G:1B7
G:064 G:065 G:065 G:066

# The back of a gatehouse, at a map's bottom edge
stamp gate_back
G:044 G:045 G:045 G:046
G:04C G:04D G:04D G:04E

stamp gate_back4
G:044 G:045 G:045 G:046
G:04C G:04D G:04D G:04E
G:04C G:04D G:04D G:04E
G:04C G:04D G:04D G:04E

# The Magnet Train's station: the big gatehouse of Route 6, door in column 2 or 3
stamp station
+G:044/o +G:045/o +G:045/o +G:045/o +G:045/o +G:046/o
G:04C G:04D G:04D G:04D G:04D G:04E
G:183 G:184 G:184 G:184 G:184 G:185
G:05C G:188 G:18A G:1B5 G:1B5 G:1B7
G:064 G:190 G:192 G:065 G:065 G:066

# A gatehouse entered from its far side, its front windows towards us: with a 'lip' in the row above
stamp gate_behind
G:044 G:045 G:045 G:046
G:183 G:184 G:184 G:185
G:1B6 G:1B5 G:1B5 G:1B7
G:064 G:065 G:065 G:066


# The six-wide gatehouses of National Park and Ilex Forest: walked through sideways, seen from behind, and with a door
stamp gate6_side
G:044 G:045 G:045 G:045 G:045 G:046
G:04C G:04D G:04D G:04D G:04D G:04E
G:04C G:04D G:04D G:04D G:04D G:04E
G:183 G:184 G:184 G:184 G:184 G:185
G:1B6 G:1B5 G:1B5 G:1B5 G:1B5 G:1B7
G:064 G:065 G:065 G:065 G:065 G:066

stamp gate6_back
G:044 G:045 G:045 G:045 G:045 G:046
G:04C G:04D G:04D G:04D G:04D G:04E
G:04C G:04D G:04D G:04D G:04D G:04E
G:04C G:04D G:04D G:04D G:04D G:04E
G:04C G:04D G:04D G:04D G:04D G:04E
G:04C G:04D G:04D G:04D G:04D G:04E

stamp gate6
G:044 G:045 G:045 G:045 G:045 G:046
G:04C G:04D G:04D G:04D G:04D G:04E
G:04C G:04D G:04D G:04D G:04D G:04E
G:04C G:04D G:04D G:04D G:04D G:04E
G:054 G:067 G:055 G:055 G:055 G:056
G:064 G:03D G:065 G:065 G:065 G:066
