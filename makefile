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