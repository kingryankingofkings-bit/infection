# Batch 1 Dependency Map
Authoritative graphs live in the master set (single source of truth, no duplication drift):
- Systems: `..\..\00_Master\Master_System_Dependency_Graph.md`
- Content: `..\..\00_Master\Master_Content_Dependency_Graph.md`
- Initialization: `..\..\00_Master\Initialization_Order.md`
- Ownership: `..\..\00_Master\Runtime_Ownership_Map.md`
- Registration: `..\..\00_Master\Master_File_Registration_Map.md`

Batch 1 critical path (build order for the engine-execution phase):
1. Compile module (all C++ present) → 2. Input assets (IA/IMC) → 3. BP_WillCharacter/BP_GraceCompanion/BP_WillPlayerController → 4. MAP_Boot + UI_MainMenu → 5. DT_Scenes_PRE/C01 + BP_WillFlowConfig → 6. MAP_PRE_Cinematic + SET-PRE-001 + LS_CS_PRE_010 → 7. MAP_C01_NewBakersfield + 4 sublevels + Data Layers → 8. Interactables + objectives + dialogue tables → 9. The 13 sequences → 10. Checkpoints/saves wiring → 11. Functional suite → 12. Package + acceptance.
