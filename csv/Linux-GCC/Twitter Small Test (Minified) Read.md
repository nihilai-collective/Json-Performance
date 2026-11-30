
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2343.87 | 0.0665364 | 120.117ms | 2889 | 160 | 97.8736 | 1175.47 | 0.00638081 | 1.03106 | 1(Win) | true |
| simdjson (reflection) | 1950.36 | 0.10463 | 149.876ms | 2889 | 160 | 349.539 | 1412.64 | 0.206155 | 1.24539 | 2(Loss) | true |
| Glaze | 1889.17 | 0.0438841 | 150.75ms | 2889 | 160 | 65.5371 | 1458.4 | 0.187198 | 1.28523 | 3(Loss) | true |
| Jsonifier (two-stage) | 1736.75 | 0.0741086 | 160.998ms | 2889 | 160 | 221.144 | 1586.39 | 0.0803067 | 1.40065 | 4(Loss) | true |
| simdjson (ondemand) | 1123.16 | 0.0546786 | 251.325ms | 2889 | 160 | 287.852 | 2453.06 | 0.0094279 | 2.18007 | 5(Loss) | true |
