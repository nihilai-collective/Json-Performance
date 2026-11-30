
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2444.15 | 0.380825 | 1001.12ms | 25388 | 2560 | 3.64328e+06 | 9906.07 | 0.401033 | 1(Win) | true |
| Jsonifier (two-stage) | 2322.49 | 0.0540262 | 1092.11ms | 25388 | 40 | 1268.87 | 10425 | 0.065751 | 2(Loss) | true |
| Glaze | 1702.18 | 0.118067 | 1531.24ms | 25388 | 40 | 11281.4 | 14224 | 0.00316376 | 3(Loss) | true |
| simdjson (ondemand) | 1560.55 | 0.097322 | 1634.09ms | 25388 | 4890 | 1.11489e+06 | 15515 | 0.0149581 | 4(Loss) | true |
