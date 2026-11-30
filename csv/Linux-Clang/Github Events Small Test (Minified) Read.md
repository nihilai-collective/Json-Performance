
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2290.67 | 0.303157 | 803.775ms | 1691 | 4890 | 22274.5 | 704.015 | 0.267218 | 2.33337 | 7.18569 | 1.40213 | 0.00118817 | 0.000128553 | 4.51083e-05 | 1(Win) | true |
| Glaze | 1919.39 | 0.303779 | 818.051ms | 1691 | 1280 | 8338.53 | 840.198 | 0.220351 | 2.75399 | 10.1307 | 1.91839 | 0.000656047 | 0.000240704 | 0.000128899 | 2(Loss) | true |
| Jsonifier (two-stage) | 1753.22 | 0.291018 | 828.514ms | 1691 | 4890 | 35039.8 | 919.829 | 0.542139 | 2.98895 | 10.4477 | 1.72383 | 0.00062039 | 0.000132422 | 3.18056e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1347.51 | 0.216801 | 858.155ms | 1691 | 4890 | 32919.6 | 1196.77 | 0.0481852 | 3.88187 | 12.343 | 2.03903 | 0.00123111 | 0.000184303 | 7.38905e-05 | 4(Loss) | true |
