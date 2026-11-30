
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3503.5 | 0.0614219 | 734.3ms | 25388 | 30 | 540.53 | 6910.77 | 0.398547 | 0.703762 | 1(Win) | true |
| Jsonifier (two-stage) | 3436.24 | 0.0818393 | 771.321ms | 25388 | 30 | 997.551 | 7046.03 | 0.0765802 | 0.717523 | 2(Loss) | true |
| Glaze | 2369.33 | 0.315494 | 1081.03ms | 25388 | 640 | 665226 | 10218.9 | 0.0778731 | 1.04201 | 3(Loss) | true |
| simdjson (ondemand) | 1959.91 | 0.170017 | 1286.86ms | 25388 | 2560 | 1.12931e+06 | 12353.6 | 0.33439 | 1.26003 | 4(Loss) | true |
