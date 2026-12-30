---
key: Cameo
summary: The picture of a unit or building in the sidebar, as the name of an SHP file without the extension.
section: sidebar#cameos
when_omitted:
  kind: value
  value: ""
  note: The sidebar shows `XXICON.SHP`.
---

All units and buildings with the same [`Image`](/keys/image/) have the same cameo, because it is read from the section of the image.

The name of the file can have up to 24 characters.

If the file is only in the [archive of one side](/formats/mix/#side-archives), the players of all other sides see `XXICON.SHP`, for example when they have captured a factory. But you can put a different picture with the same name into the archive of each side.

Superweapons use [`SidebarImage`](/keys/sidebarimage/) instead.
