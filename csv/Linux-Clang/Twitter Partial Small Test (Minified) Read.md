
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 7092.94 | 0.145173 | 42.6003ms | 2889 | 80 | 25.4391 | 388.438 | 0.0289538 | 0.324191 | 1(Win) | true |
| Jsonifier | 6846.51 | 0.141262 | 43.6329ms | 2889 | 160 | 51.704 | 402.419 | 0.260044 | 0.337273 | 2(Loss) | true |
| simdjson (ondemand) | 6118.51 | 0.123885 | 48.2368ms | 2889 | 80 | 24.8962 | 450.3 | 0.311873 | 0.37963 | 3(Loss) | true |
| Glaze | 3130.68 | 0.290455 | 90.9605ms | 2889 | 4890 | 31950.9 | 880.053 | 0.172051 | 0.765828 | 4(Loss) | true |
