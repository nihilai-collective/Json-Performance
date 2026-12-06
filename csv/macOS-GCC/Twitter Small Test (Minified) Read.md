
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2260.74 | 0.678969 | 125.764ms | 2889 | 2560 | 175280 | 1218.7 | 1.01527 | 1(Win) | true |
| Glaze | 2009.75 | 0.716569 | 140.999ms | 2889 | 2560 | 247040 | 1370.9 | 0.385118 | 2(Loss) | true |
| Jsonifier (two-stage) | 1970.57 | 0.516436 | 143.679ms | 2889 | 4890 | 254949 | 1398.16 | 0.13158 | 3(Loss) | true |
| simdjson (reflection) | 1405.62 | 0.210572 | 199.731ms | 2889 | 4890 | 83304.2 | 1960.1 | 0.27633 | 4(Loss) | true |
| simdjson (ondemand) | 1162.59 | 0.312397 | 240.863ms | 2889 | 4890 | 268020 | 2369.86 | 0.133455 | 5(Loss) | true |
