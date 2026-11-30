
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2298.53 | 0.247375 | 115.124ms | 2632 | 30 | 218.93 | 1092.03 | 0.061011 | 1.04973 | 1(Win) | true |
| Jsonifier (two-stage) | 2076.9 | 0.0370891 | 125.098ms | 2632 | 320 | 64.2962 | 1208.57 | 0.0315356 | 1.16558 | 2(Loss) | true |
| Glaze | 1868.54 | 0.0992556 | 134.345ms | 2632 | 30 | 53.3333 | 1343.33 | 0.200589 | 1.29702 | 3(Loss) | true |
| simdjson (reflection) | 1801.28 | 0.220288 | 144.82ms | 2632 | 160 | 1507.69 | 1393.49 | 0.0534015 | 1.34792 | 4(Loss) | true |
| simdjson (ondemand) | 1704.9 | 0.311225 | 151.975ms | 2632 | 30 | 629.857 | 1472.27 | 0.0294417 | 1.42575 | 5(Loss) | true |
