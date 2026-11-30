
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1225.05 | 0.165453 | 651.013ms | 8051 | 40 | 4301.28 | 6267.5 | 0.0665247 | 2.00352 | 1(Win) | true |
| Jsonifier (two-stage) | 1107.04 | 0.0738241 | 727.416ms | 8051 | 160 | 4194.58 | 6935.62 | 0.0810373 | 2.21974 | 2(Loss) | true |
| Glaze | 834.98 | 0.366266 | 946.7ms | 8051 | 640 | 725973 | 9195.47 | 0.301667 | 2.95611 | 3(Loss) | true |
| simdjson (ondemand) | 704.727 | 0.214757 | 1106.13ms | 8051 | 2560 | 1.4015e+06 | 10895 | 0.30244 | 3.49733 | 4(Loss) | true |
