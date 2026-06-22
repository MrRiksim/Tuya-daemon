local ConfigService = require("api/ConfigService")

local Tuya_Daemon = ConfigService:new({
	 delete = false,                -- Disable deletion of UCI sections
	 create = false,                -- Disable creation of UCI sections
	--  general_section = "main",   -- General UCI section name
	-- anonymous = true,            -- Create UCI anonymous sections
	-- increment_name = true,       -- Create UCI sections with numeric incremental names
})

local ConfigTuya = Tuya_Daemon:section(
	"tuya_daemon", -- UCI config name
	"tuya_daemon"  -- UCI section type
)
ConfigTuya:make_primary()

    local enable = ConfigTuya:option("enable")
		function enable:validate(value)
			return self.dt:is_bool(value)
		end

		function enable:set(value)
			self:table_set(self.config, self.sid, "enable", value)
		end

	local device_id = ConfigTuya:option("device_id")
        device_id.maxlength = 50

        function device_id:set(value)
			self:table_set(self.config, self.sid, "device_id", value)
		end

        function device_id:get()
			return self:table_get(self.config, self.sid, "device_id")
		end

    local device_secret = ConfigTuya:option("device_secret")
        device_secret.maxlength = 50

        function device_secret:set(value)
			self:table_set(self.config, self.sid, "device_secret", value)
		end

        function device_secret:get()
			return self:table_get(self.config, self.sid, "device_secret")
		end

    local product_id = ConfigTuya:option("product_id")
        product_id.maxlength = 50

        function product_id:set(value)
			self:table_set(self.config, self.sid, "product_id", value)
		end

        function product_id:get()
			return self:table_get(self.config, self.sid, "product_id")
		end

return Tuya_Daemon