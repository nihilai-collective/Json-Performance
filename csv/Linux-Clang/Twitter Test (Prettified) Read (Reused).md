
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3159.04 | 0.112392 | 5819.6ms | 631514 | 160 | 7.34599e+06 | 190646 | 0.278271 | 0.783616 | 1(Win) | true |
| Jsonifier (two-stage) | 2535.75 | 0.252883 | 6937.49ms | 631514 | 40 | 1.44296e+07 | 237508 | 0.265167 | 0.976279 | 2(Loss) | true |
| Glaze | 2125.71 | 0.0817531 | 7731.24ms | 631514 | 640 | 3.43359e+07 | 283322 | 1.00706 | 1.1646 | 3(Loss) | true |
| simdjson (ondemand) | 1301.34 | 0.417266 | 6254.66ms | 631514 | 80 | 2.98334e+08 | 462800 | 0.242617 | 1.90243 | 4(Loss) | true |
