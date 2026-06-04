import esphome.codegen as cg
from esphome.components import climate_ir, select
import esphome.config_validation as cv
from esphome.const import CONF_ID

CODEOWNERS = ["@local"]
AUTO_LOAD = ["climate_ir", "select"]

dlet_ir_ns = cg.esphome_ns.namespace("dlet_ir")
DletIrClimate = dlet_ir_ns.class_("DletIrClimate", climate_ir.ClimateIR)
DletIrVaneSelect = dlet_ir_ns.class_("DletIrVaneSelect", select.Select)

CONF_DEFAULT_VANE = "default_vane"
CONF_DEFAULT_WANE = "default_wane"
CONF_VANE = "vane"
CONF_WANE = "wane"

VANE_OPTIONS = ["Auto", "Position 1", "Position 2", "Position 3", "Position 4", "Position 5"]
SELECT_SCHEMA = getattr(select, "SELECT_SCHEMA", None) or getattr(select, "_SELECT_SCHEMA")

if hasattr(climate_ir, "climate_ir_with_receiver_schema"):
    CONFIG_SCHEMA = climate_ir.climate_ir_with_receiver_schema(DletIrClimate).extend(
        {
            cv.Optional(CONF_DEFAULT_VANE, default=2): cv.int_range(min=0, max=5),
            cv.Optional(CONF_DEFAULT_WANE): cv.int_range(min=0, max=5),
            cv.Optional(CONF_VANE): SELECT_SCHEMA.extend(
                {
                    cv.GenerateID(): cv.declare_id(DletIrVaneSelect),
                }
            ),
            cv.Optional(CONF_WANE): SELECT_SCHEMA.extend(
                {
                    cv.GenerateID(): cv.declare_id(DletIrVaneSelect),
                }
            ),
        }
    )
else:
    CONFIG_SCHEMA = climate_ir.CLIMATE_IR_WITH_RECEIVER_SCHEMA.extend(
        {
            cv.GenerateID(): cv.declare_id(DletIrClimate),
            cv.Optional(CONF_DEFAULT_VANE, default=2): cv.int_range(min=0, max=5),
            cv.Optional(CONF_DEFAULT_WANE): cv.int_range(min=0, max=5),
            cv.Optional(CONF_VANE): SELECT_SCHEMA.extend(
                {
                    cv.GenerateID(): cv.declare_id(DletIrVaneSelect),
                }
            ),
            cv.Optional(CONF_WANE): SELECT_SCHEMA.extend(
                {
                    cv.GenerateID(): cv.declare_id(DletIrVaneSelect),
                }
            ),
        }
    )


async def to_code(config):
    if hasattr(climate_ir, "new_climate_ir"):
        var = await climate_ir.new_climate_ir(config)
    else:
        var = cg.new_Pvariable(config[CONF_ID])
        await climate_ir.register_climate_ir(var, config)
    default_vane = config.get(CONF_DEFAULT_WANE, config[CONF_DEFAULT_VANE])
    cg.add(var.set_default_vane(default_vane))

    vane_config = config.get(CONF_VANE, config.get(CONF_WANE))
    if vane_config is not None:
        vane = cg.new_Pvariable(vane_config[CONF_ID])
        await select.register_select(vane, vane_config, options=VANE_OPTIONS)
        cg.add(vane.set_parent(var))
        cg.add(var.set_vane_select(vane))
