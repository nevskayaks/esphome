# import esphome.codegen as cg
# from esphome.components import time, sx127x
# import esphome.config_validation as cv
# from esphome.const import CONF_ID, CONF_SENSOR_DATAPOINT, CONF_TIME_ID, CONF_TRIGGER_ID

# DEPENDENCIES = ["sx127x"]

# velux_ns = cg.esphome_ns.namespace("velux")
# Velux = velux_ns.class_("Velux", cg.Component, sx127x.SX127x)

MULTI_CONF = True

# CONF_VELUX_ID = "velux_id"
# CONFIG_SCHEMA = (
#     cv.Schema(
#         {
#             cv.GenerateID(): cv.declare_id(Velux),
#         }
#     )
#     .extend(cv.COMPONENT_SCHEMA)
#     .extend(sx127x.CONFIG_SCHEMA)
# )


async def to_code(config):
    pass
