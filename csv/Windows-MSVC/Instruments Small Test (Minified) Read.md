
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1325.7 | 0.173198 | 359.69ms | 4669 | 80 | 2707.28 | 3358.75 | 0.111773 | 1.8554 | 1(Win) | true |
| Jsonifier (two-stage) | 950.417 | 0.180049 | 485.345ms | 4669 | 40 | 2846.15 | 4685 | 0.392857 | 2.58677 | 2(Loss) | true |
| Glaze | 780.193 | 0.248814 | 582.643ms | 4669 | 2560 | 516220 | 5707.19 | 0.176275 | 3.15618 | 3(Loss) | true |
| simdjson (ondemand) | 684.68 | 0.17264 | 656.997ms | 4669 | 30 | 3781.61 | 6503.33 | 0.204604 | 3.59419 | 4(Loss) | true |
