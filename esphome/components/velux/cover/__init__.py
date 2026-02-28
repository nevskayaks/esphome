from esphome import core
import esphome.codegen as cg
from esphome.components import button, cover

# from esphome.components.sx127x import SX127XComponent
import esphome.components.template.button as template_button
import esphome.config_validation as cv
from esphome.const import CONF_DISABLED_BY_DEFAULT, CONF_ID, CONF_NAME

from .. import CONF_VELUX_ID, Velux, velux_ns

CONF_ADDRESS = "address"
CONF_PAIR_BUTTON = "pair_button"
CONF_SEQUENCE = "sequence"

DEPENDENCIES = ["velux"]

VeluxCover = velux_ns.class_("VeluxCover", cover.Cover, cg.Component)

CONFIG_SCHEMA = cv.All(
    cover.cover_schema(VeluxCover)
    .extend(
        {
            cv.GenerateID(CONF_VELUX_ID): cv.use_id(Velux),
            cv.Required(CONF_ADDRESS): cv.hex_uint32_t,
            cv.Optional(CONF_PAIR_BUTTON, default={}): button.BUTTON_SCHEMA,
            cv.Optional(CONF_SEQUENCE): cv.hex_uint16_t,
        },
    )
    .extend(cv.COMPONENT_SCHEMA),
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await cover.register_cover(var, config)

    bid = core.ID(
        f"{config[CONF_ID]}_pair_button",
        is_declaration=True,
        type=template_button.TemplateButton,
    )
    pair_button = await button.new_button(
        {
            CONF_ID: bid,
            CONF_NAME: f"{config[CONF_NAME]} Pair",
            CONF_DISABLED_BY_DEFAULT: False,
        }
    )

    callback = await cg.process_lambda(core.Lambda(f"{var}->pair();"), [])
    cg.add(
        pair_button.add_on_press_callback(
            # core.Lambda(f'{pair_button}->publish_state("Status Reset!");')
            callback
        )
    )

    paren = await cg.get_variable(config[CONF_VELUX_ID])
    cg.add(var.set_velux_parent(paren))
    cg.add(var.set_address(config[CONF_ADDRESS]))

    if CONF_SEQUENCE in config:
        cg.add(var.set_sequence(config[CONF_SEQUENCE]))
