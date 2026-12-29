if(CONFIG_FUTURA_STATUS_LEDS)
  target_sources(app PRIVATE src/futura_status.c)
endif()

if(CONFIG_FUTURA_BACKLIGHT_FADE)
  target_sources(app PRIVATE src/futura_fade.c)
endif()
