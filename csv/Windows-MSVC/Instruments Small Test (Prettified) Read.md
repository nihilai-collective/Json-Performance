
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2503.84 | 0.119885 | 306ms | 7932 | 1280 | 16791.4 | 3021.17 | 0.188416 | 1.20717 | 1(Win) | true |
| Jsonifier (two-stage) | 2300.29 | 0.108955 | 331.12ms | 7932 | 2560 | 32865.3 | 3288.52 | 0.0522379 | 1.31366 | 2(Loss) | true |
| Glaze | 1749.45 | 0.193664 | 434.022ms | 7932 | 4890 | 342902 | 4323.95 | 0.19283 | 1.72952 | 3(Loss) | true |
| simdjson (ondemand) | 1470.27 | 0.138387 | 518.187ms | 7932 | 4890 | 247896 | 5145.01 | 0.304839 | 2.05938 | 4(Loss) | true |
