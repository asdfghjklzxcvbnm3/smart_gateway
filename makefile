log_hed := thirdparty/log/log.h thirdparty/log/log.c

log :test/make_test/log.c $(log_hed) 
	 - gcc $^ -o $@ -I thirdparty
	 -./$@
	 -rm $@
CFLAGS := -g -o0 -Wall

cJson_hed := thirdparty/cJson/cJson.h thirdparty/cJson/cJson.c
cJson_test :test/cJson_test.c $(cJson_hed) $(log_hed)
	 - gcc $(CFLAGS) $^ -o $@ -I thirdparty
	 -./$@
	 -rm $@
app_common := app/app_common.c app/app_common.h
app_common_test :test/time_test.c $(app_common) $(log_hed)
	 - gcc  $^ -o $@ -I app -I thirdparty -Iapp
	 -./$@
	 -rm $@



app_message := app/app_message.h app/app_message.c
masg_test :test/masg_test.c $(app_message) $(log_hed) $(cJson_hed) $(app_common)
	 - gcc $^ -o $@ -I app -I thirdparty -Iapp
	 - ./$@
	 - rm $@

mqtt_test: test/mqtt_test.c
	-gcc $^ -o $@ -lpaho-mqtt3c
	-./$@
	-rm $@

app_mqtt := app/app_mqtt.h app/app_mqtt.c
app_mqtt_test: test/app_mqtt_test.c $(app_mqtt) $(log_hed)
	-gcc $^ -o $@ -I thirdparty -I app -lpaho-mqtt3c
	-./$@
	-rm $@



app_pool:=app/app_pool.h app/app_pool.c
app_pool_test: test/app_pool_test.c $(log_hed) $(app_pool)
	-gcc $^ -o $@  -Ithirdparty/log -Iapp
	-./$@
	-rm $@

app_buffer := app/app_buffer.h app/app_buffer.c
app_buffer_test: test/app_buffer_test.c $(app_buffer) $(log_hed)
	-gcc $^ -o $@ -I thirdparty/log -I app
	-./$@
	-rm $@


app_device:=app/app_device.c app/app_device.h
app_device_test: test/app_device_test.c $(app_device) $(log_hed) $(app_buffer) $(app_message) $(app_common) $(cJson_hed) $(app_pool) $(app_mqtt)
	-gcc $^ -o $@  -I thirdparty -I app -lpaho-mqtt3c
	-./$@
	-rm $@