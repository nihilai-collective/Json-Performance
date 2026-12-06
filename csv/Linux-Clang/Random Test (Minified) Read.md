
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1384.43 | 0.119739 | 8221.78ms | 461466 | 160 | 2.31811e+07 | 317885 | 0.357925 | 1.78815 | 1(Win) | true |
| Jsonifier (two-stage) | 1322.19 | 0.0979022 | 8553.82ms | 461466 | 1280 | 1.35922e+08 | 332848 | 0.907143 | 1.87232 | 2(Loss) | true |
| Glaze | 1086.54 | 0.0645148 | 5182.52ms | 461466 | 640 | 4.37003e+07 | 405035 | 0.0134411 | 2.27844 | 3(Loss) | true |
| simdjson (ondemand) | 769.278 | 0.15898 | 7237.99ms | 461466 | 30 | 2.48154e+07 | 572079 | 0.0244548 | 3.2182 | 4(Loss) | true |
