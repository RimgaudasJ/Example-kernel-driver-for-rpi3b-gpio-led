#include <linux/init.h>

#include <linux/kernel.h>

#include <linux/module.h>

#include <linux/platform_device.h>

#include <linux/of.h>

#include <linux/slab.h>

#include <linux/gpio/consumer.h>

#include <linux/workqueue.h>



static const struct of_device_id my_led_of_match[] = {

{ .compatible = "mycompany,my-leds" },

{ }

};

MODULE_DEVICE_TABLE(of, my_led_of_match);



static bool turn_on = false;

module_param(turn_on, bool, 0644);

MODULE_PARM_DESC(turn_on, "Turn LED on");



static int interval = 0;

module_param(interval, int, 0644);

MODULE_PARM_DESC(interval, "Blink interval in seconds (0 = steady on/off)");



struct my_led_data {

struct delayed_work blink_work;

bool turn_on;

int interval;

struct gpio_desc *led_desc;

};



static void my_led_blink_work(struct work_struct *work)

{

struct my_led_data *data = container_of(work, struct my_led_data, blink_work.work);

gpiod_set_value(data->led_desc, !gpiod_get_value(data->led_desc));

schedule_delayed_work(&data->blink_work, data->interval * HZ);

}



static int my_led_probe(struct platform_device *pdev)

{

struct my_led_data *data;

struct device_node *child;



data = devm_kzalloc(&pdev->dev, sizeof(*data), GFP_KERNEL);

if (!data)

return -ENOMEM;



child = of_get_next_available_child(pdev->dev.of_node, NULL);

if (!child)

return dev_err_probe(&pdev->dev, -EINVAL,

"No child LED node found under %pOF\n", pdev->dev.of_node);



data->led_desc = devm_fwnode_gpiod_get_index(&pdev->dev,

of_fwnode_handle(child), NULL, 0, GPIOD_OUT_LOW, "my_led");

of_node_put(child);

if (IS_ERR(data->led_desc))

return PTR_ERR(data->led_desc);



	data->turn_on = turn_on;

	data->interval = interval;
	if (data->interval < 0)
		data->interval = 0;



platform_set_drvdata(pdev, data);



INIT_DELAYED_WORK(&data->blink_work, my_led_blink_work);



if (data->interval > 0)

schedule_delayed_work(&data->blink_work, data->interval * HZ);

else

gpiod_set_value(data->led_desc, data->turn_on);



dev_info(&pdev->dev,

"LED=%s interval=%ds\n",

data->turn_on ? "on" : "off",

data->interval);



return 0;

}



static void my_led_remove(struct platform_device *pdev)

{

struct my_led_data *data = platform_get_drvdata(pdev);



cancel_delayed_work_sync(&data->blink_work);

gpiod_set_value(data->led_desc, 0);

}



static struct platform_driver my_led_driver = {

.probe = my_led_probe,

.remove = my_led_remove,

.driver = {

.name = "my_led_driver",

.of_match_table = my_led_of_match,

},

};



static int __init module_start(void)

{

printk(KERN_INFO "my_led_driver: turn_on=%d interval=%d\n", turn_on, interval);



return platform_driver_register(&my_led_driver);

}



static void __exit module_end(void)

{

platform_driver_unregister(&my_led_driver);

}



module_init(module_start);

module_exit(module_end);



MODULE_LICENSE("GPL");

MODULE_AUTHOR("Rimgaudas Jurkaitis");

MODULE_DESCRIPTION("Simple DT LED Driver"); 

