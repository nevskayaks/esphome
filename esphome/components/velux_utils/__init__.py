import esphome.codegen as cg
import esphome.config_validation as cv

velux_utils_component_ns = cg.esphome_ns.namespace("velux_utils")
VeluxUtilsComponent = velux_utils_component_ns.class_(
    "VeluxUtilsComponent", cg.Component
)

CONFIG_SCHEMA = cv.Schema({}).extend(cv.COMPONENT_SCHEMA)

MULTI_CONF = True


async def to_code(config):
    pass
