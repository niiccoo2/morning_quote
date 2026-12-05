### Build Journal

CS means Chip Select. Put it on a ground if there is only one device on SPI bus.

DC means display controller? I think that might mean that you do something with it when talking to the controller, but not data to get printed to the screen? Not sure. Just read up more, and it seems that DC is a toggle for if you are sending display data vs if you are trying to talk to the display controller itself.

Found [this](https://github.com/ZinggJM/GxEPD2/tree/master) library and seems like the best of the three I have seen, think I am going to try to use it. Need to figure out where I can define the pins that I'm going to be using. I hope that getting WIFI working won't be hell either, but it shouldn't be, because it is just going to be a simple GET request. Also gotta figure out how I import it into the project.

Got the screen working, should be easy from now on. Here are the remaining things to do:

- [ ] Get text flipped
- [ ] Connect to WiFi
- [ ] Fetch quote and weather
- [ ] Set up sleeping logic
- [ ] Read battery voltage
- [ ] Tell you when to charge
