# EARTH · A ZX observatory

OS V + V-Bus 2.0.0-dev.7 includes this application and [service](../../services/earth.py). Start V-Bus, check the connection with `NET`, then type `VAPP EARTH`. Press U to grant the app access to SVC.EARTH for this run, then Y to launch. Share and WEB may stay off. Keep the host online. An older user-installed EARTH service takes precedence. Use a fresh profile to try the bundled version.

[Watch the film](https://spectrumv.pl/#film-earth) · [Polski](README-pl.md)

1. [USGS](https://earthquake.usgs.gov/earthquakes/feed/v1.0/geojson.php) shows up to twelve earthquakes of magnitude 2.5 and above from the past day.
2. [NASA EONET](https://eonet.gsfc.nasa.gov/docs/v3) supplies storm tracks from the last 60 days. Some storms have already ended.
3. The same catalogue supplies open volcano reports. An open report does not necessarily mean an ongoing eruption.
4. [NOAA GOES](https://www.swpc.noaa.gov/products/goes-x-ray-flux) shows the peak solar X-ray flux in each time bin. The logarithmic scale adapts to the interval.

O/P moves between events or 24, 6 and 1 hour charts. R refreshes a category. Space exits. Observation times are UTC. Data can be delayed. For visualisation only.

The host projects [Natural Earth](https://www.naturalearthdata.com/about/terms-of-use/) coastlines and returns 4 KiB per view. The Z80 draws on the second screen and animates the marker locally at 50 Hz. The film uses a Z80 simulator. Hardware tests are pending.

To build from this directory, run the following in a fresh checkout.

    sjasmplus --nologo --inc=.. --raw=../EARTH.BIN MAIN.ASM
    python3 -B ../pack.py . ../NEW.VAPP --bin ../EARTH.BIN
