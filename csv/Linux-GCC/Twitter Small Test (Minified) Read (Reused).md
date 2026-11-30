
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2630.81 | 0.0343532 | 116.719ms | 2889 | 640 | 82.8377 | 1047.27 | 0.142876 | 0.914169 | 1(Win) | true |
| Glaze | 2074.28 | 0.054196 | 141.604ms | 2889 | 80 | 41.4557 | 1328.25 | 0.0752304 | 1.16847 | 2(Loss) | true |
| simdjson (reflection) | 2041.52 | 0.131218 | 141.953ms | 2889 | 160 | 501.757 | 1349.56 | 0.16552 | 1.18771 | 3(Loss) | true |
| Jsonifier (two-stage) | 1899.23 | 0.0899292 | 152.555ms | 2889 | 160 | 272.309 | 1450.67 | 0.120779 | 1.27881 | 4(Loss) | true |
| simdjson (ondemand) | 1150.32 | 0.0979282 | 244.813ms | 2889 | 80 | 440.111 | 2395.12 | 0.030279 | 2.12716 | 5(Loss) | true |
