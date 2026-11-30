
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2294.41 | 1.24253 | 159.779ms | 3808 | 640 | 247541 | 1582.8 | 2.30093 | 1(Win) | true |
| Jsonifier (two-stage) | 2135.98 | 0.650544 | 180.61ms | 3808 | 2560 | 313180 | 1700.2 | 2.60082 | 2(Loss) | true |
| Glaze | 2061.06 | 0.408722 | 183.136ms | 3808 | 4890 | 253617 | 1762 | 1.29391 | 3(Loss) | true |
| simdjson (reflection) | 1657.33 | 0.367416 | 225.785ms | 3808 | 4890 | 316959 | 2191.23 | 0.298737 | 4(Loss) | true |
| simdjson (ondemand) | 1351.14 | 0.416314 | 270.75ms | 3808 | 2560 | 320535 | 2687.8 | 0.0744657 | 5(Loss) | true |
