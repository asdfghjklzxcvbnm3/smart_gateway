log := ../../thirdparty/log/log.h ../../thirdparty/log/log.c
create:01,create.c $(log)
	-gcc $^ -o $@
	-./$@
	-rm $@

sum_sqre:02,sum_sqr.c 
	-gcc $^ -o $@
	-./$@
	-rm $@
sum_sqre_thread:03,sum_sqr_thread.c
	-gcc $^ -o $@ -lpthread
	-./$@
	-rm $@
cancel_thread:04,cancel.c
	-gcc $^ -o $@ -lpthread
	-./$@
	-rm $@
race_condition:05,race_condition.c
	-gcc $^ -o $@ -lpthread
	-./$@
	-rm $@
semaphore:06,mqueue.c
	-gcc $^ -o $@ -lpthread
	-./$@
	-rm $@