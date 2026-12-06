
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1741.48 | 0.128491 | 457.334ms | 7932 | 80 | 2492.09 | 4343.75 | 0.827626 | 1.41317 | 1(Win) | true |
| Jsonifier | 1716.3 | 0.371234 | 449.2ms | 7932 | 2560 | 685349 | 4407.46 | 1.06536 | 1.43284 | 2(Loss) | true |
| simdjson (ondemand) | 1203.01 | 0.199517 | 645.551ms | 7932 | 4890 | 769654 | 6288.02 | 0.802937 | 2.04784 | 3(Loss) | true |
| Glaze | 1175.07 | 0.0931998 | 663.657ms | 7932 | 80 | 2879.75 | 6437.5 | 0.155581 | 2.09652 | 4(Loss) | true |
