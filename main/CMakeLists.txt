idf_component_register(
  SRCS "main.c" "optiga_demo_signing.c"
  PRIV_REQUIRES spi_flash optiga
  INCLUDE_DIRS ""
)
