from esphome import core
import esphome.codegen as cg
from esphome.components import button, cover

# from esphome.components.sx127x import SX127XComponent
import esphome.components.template.button as template_button
import esphome.config_validation as cv
from esphome.const import CONF_DISABLED_BY_DEFAULT, CONF_ID, CONF_NAME

from .. import CONF_VELUX_ID, Velux, velux_ns

# CONF_SX127X_ID = "sx127x_id"
CONF_PAIR_BUTTON = "pair_button"

DEPENDENCIES = ["velux"]  # , "sx127x"]

VeluxCover = velux_ns.class_("VeluxCover", cover.Cover, cg.Component)
# Button_ = button.button_ns.class_('Button', button.Button)

CONFIG_SCHEMA = cv.All(
    cover.cover_schema(VeluxCover)
    .extend(
        {
            cv.GenerateID(CONF_VELUX_ID): cv.use_id(Velux),
            # cv.GenerateID(CONF_SX127X_ID): cv.use_id(SX127XComponent),
            cv.Optional(CONF_PAIR_BUTTON, default={}): button.BUTTON_SCHEMA.extend(
                {
                    # cv.GenerateID(): cv.declare_id(button.Button)
                }
            ),
        },
    )
    .extend(cv.COMPONENT_SCHEMA),
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await cover.register_cover(var, config)

    # sx127x_hub = await cg.get_variable(config[CONF_SX127X_ID])
    # cg.add(var.set_sx127x(sx127x_hub))

    # child_button_var = cg.new_Pvariable(config[CONF_PAIR_BUTTON_ID], button.Button)
    # print(config[CONF_PAIR_BUTTON])
    # pair_button = await button.new_button(config[CONF_PAIR_BUTTON])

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
    # TODO: EntityCategory.CONFIG

    # cg.add(pair_button.on_press_trigger.add_action(
    #     cg.lambda_(f"id({var.name}).pair();")
    # ))
    # cg.add(pair_button.add_on_press_callback(() {}))

    callback = await cg.process_lambda(core.Lambda(f"{var}->pair();"), [])
    cg.add(
        pair_button.add_on_press_callback(
            # core.Lambda(f'{pair_button}->publish_state("Status Reset!");')
            callback
        )
    )

    # cg.add(child_button_var.set_name(dynamic_button_name))
    paren = await cg.get_variable(config[CONF_VELUX_ID])
    cg.add(var.set_velux_parent(paren))
