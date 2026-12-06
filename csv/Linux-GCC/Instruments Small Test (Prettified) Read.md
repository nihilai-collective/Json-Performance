
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3428.61 | 0.0850354 | 225.099ms | 7932 | 30 | 105.597 | 2206.3 | 0.042321 | 0.713246 | 1(Win) | true |
| Jsonifier | 3336.42 | 0.0770708 | 229.771ms | 7932 | 80 | 244.272 | 2267.26 | 0.139291 | 0.733042 | 2(Loss) | true |
| simdjson (reflection) | 2482.4 | 0.278846 | 315.441ms | 7932 | 1280 | 92419.4 | 3047.28 | 0.157406 | 0.988515 | 3(Loss) | true |
| Glaze | 2202.24 | 0.0821674 | 345.296ms | 7932 | 40 | 318.635 | 3434.93 | 0.266361 | 1.11577 | 4(Loss) | true |
| simdjson (ondemand) | 1785.98 | 0.413664 | 442.894ms | 7932 | 640 | 196466 | 4235.52 | 0.167875 | 1.37765 | 5(Loss) | true |
