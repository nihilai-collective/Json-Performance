
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2701.63 | 0.0729909 | 900.108ms | 25388 | 4890 | 209243 | 8961.95 | 0.017396 | 1(Win) | true |
| Jsonifier (two-stage) | 2347.34 | 0.0344312 | 1040.13ms | 25388 | 80 | 1009.02 | 10314.6 | 0.0605569 | 2(Loss) | true |
| Glaze | 1756.24 | 0.0541288 | 1388.82ms | 25388 | 4890 | 272303 | 13786.2 | 0.154072 | 3(Loss) | true |
| simdjson (ondemand) | 1636.06 | 0.0631546 | 1500.49ms | 25388 | 80 | 6988.11 | 14798.9 | 0.0136008 | 4(Loss) | true |
