import esphome.codegen as cg
from esphome.components import sx127x
import esphome.config_validation as cv
from esphome.const import CONF_ID

DEPENDENCIES = ["sx127x"]

velux_ns = cg.esphome_ns.namespace("velux")
Velux = velux_ns.class_("Velux", cg.Component)

CONF_VELUX_ID = "velux_id"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(Velux),
        cv.GenerateID(sx127x.CONF_SX127X_ID): cv.use_id(sx127x.SX127x),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    hub = await cg.get_variable(config[sx127x.CONF_SX127X_ID])
    cg.add(var.set_sx127x(hub))
