# Build Journal

CS means Chip Select. Put it on a ground if there is only one device on SPI bus.

DC means display controller? I think that might mean that you do something with it when talking to the controller, but not data to get printed to the screen? Not sure. Just read up more, and it seems that DC is a toggle for if you are sending display data vs if you are trying to talk to the display controller itself.

Found [this](https://github.com/ZinggJM/GxEPD2/tree/master) library and seems like the best of the three I have seen, think I am going to try to use it. Need to figure out where I can define the pins that I'm going to be using. I hope that getting WIFI working won't be hell either, but it shouldn't be, because it is just going to be a simple GET request. Also gotta figure out how I import it into the project.

Got the screen working, should be easy from now on. Here are the remaining things to do:

- [x] Get LED off (the pin was inverted, HIGH makes LED off)
- [x] Get text flipped
- [x] Test text wrapping
- [x] Connect to WiFi
  - [x] Have vars for ssid and password SECRET
- [ ] Sync clock
- [ ] For this, we should just somehow use internet to fix how long until 4am next day
- [ ] Fetch quote and weather
  - [ ] Weather
    - [ ] High
    - [ ] Low
    - [ ] Sunrise
    - [ ] Sunset
    - [ ] Rain
    - [ ] Have vars for location
  - [ ] Quote
- [ ] Display date
- [ ] Set up sleeping logic
- [ ] Read battery voltage
- [ ] Tell you when to charge
- [ ] Add meal of the day

Did some math and if my calculations are correct, it will last 720 days on one charge, which is crazy. I don't know if I did anything wrong, but if correct, that is awesome.

Very useful message for how to hide secrets. I knew this was what I wanted, but wasn't really sure how:

```Edit: u/ddl_smurf correctly said that the src directory should be used instead of include - fixed.

Use exactly the same approach.

The arduino_secrets.h is a plain header file which is treated like a bit of a special case by the Arduino IDE.

To achieve something similar in the PlatformIO,

    create a secrets.h header somewhere in your project's src directory.

    add your secrets to the header (roughly #define SECRET_WIFI_SSID "ssid")

    add srcsecrets.h to your .gitignore to make sure you're not committing your headers

    #include your secrets.h wherever you need the secrets

There's no magic involved, these are plain C defines.

```

Now gotta figure out how to run multiple display commands without clearing the screen. Aghhhh, why is this so hard...

Not writing the cleanest code now, as I just want this to work, but I think I found a decent way to pass everything into the print function. It isn't a great way in my opinion, but it works.
