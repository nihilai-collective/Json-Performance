
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2983.97 | 0.0847318 | 2191.68ms | 53331 | 30 | 6257.29 | 17044.6 | 0.191483 | 0.828426 | 1(Win) | true |
| Jsonifier (two-stage) | 2067.75 | 0.0686498 | 2937.66ms | 53331 | 4890 | 1.39428e+06 | 24597 | 0.0718495 | 1.19601 | 2(Loss) | true |
| Glaze | 1853.39 | 0.121406 | 3407.02ms | 53331 | 1280 | 1.42075e+06 | 27441.9 | 0.086989 | 1.33459 | 3(Loss) | true |
| simdjson (ondemand) | 1082.65 | 0.0590912 | 5305.99ms | 53331 | 2560 | 1.97275e+06 | 46977.8 | 0.0837641 | 2.28545 | 4(Loss) | true |
