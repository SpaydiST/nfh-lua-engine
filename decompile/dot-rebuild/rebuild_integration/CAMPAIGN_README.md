# Native Build 84 catalog adapter

The patched parseGroupedLevelData preserves ordered sets, states and nextset
links even when sets have no levels. readCampaignCatalog maps these groups
into the portable application UserData catalog, with range and state checks.
This is separate from the existing flat parseCatalogXml for the rebuilt
interchange format. It does not open or write original userdata.ngh.

The actual private showcase leveldata.xml has a UTF-16LE BOM, no encoding
attribute in its XML declaration, four sets and three playable levels in
set01 (Peep/Sofa/Mail). Prior code failed raw input at byte 0; converting the
same input to UTF-8 passed. New tests cover an authored equivalent, malformed
grouped variants, and local raw input as an optional CLI argument. The private
fixture is not part of the source folder.
