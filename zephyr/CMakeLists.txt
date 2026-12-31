# Add the listener to app before ZMK's HID listener sends the key report.
target_sources_ifdef(CONFIG_SHIELD_FORAGER_LEFT app PRIVATE forager_caps_word.c)
