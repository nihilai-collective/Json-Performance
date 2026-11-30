
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1801.75 | 0.423019 | 9750.51ms | 183677 | 80 | 1.35311e+07 | 97221.2 | 0.251347 | 1.37368 | 1(Win) | true |
| Jsonifier (two-stage) | 1750.85 | 0.418702 | 5467.04ms | 183677 | 80 | 1.40382e+07 | 100048 | 0.14223 | 1.41343 | 2(Loss) | true |
| Glaze | 1276.51 | 0.222327 | 7109.04ms | 183677 | 320 | 2.97846e+07 | 137224 | 0.353097 | 1.93906 | 3(Loss) | true |
| simdjson (ondemand) | 1247.38 | 0.174543 | 7176ms | 183677 | 640 | 3.845e+07 | 140429 | 0.223922 | 1.98427 | 4(Loss) | true |
