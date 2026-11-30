
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3031.96 | 0.102429 | 1160.13ms | 11812 | 2560 | 37075.1 | 3715.35 | 0.0739624 | 1.6693 | 8.25864 | 1.51719 | 0.00288226 | 2.18594e-05 | 5.19202e-06 | 1(Win) | true |
| Glaze | 2026.52 | 0.0709624 | 1343.51ms | 11812 | 4890 | 76087 | 5558.69 | 0.302668 | 2.47943 | 12.5687 | 2.40493 | 0.000890987 | 3.17517e-05 | 9.64324e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 1916.58 | 0.086356 | 1383.55ms | 11812 | 4890 | 125976 | 5877.56 | 0.233306 | 2.65109 | 13.4208 | 2.1413 | 0.00447084 | 6.52693e-05 | 3.65647e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1132.88 | 0.0735256 | 1793.38ms | 11812 | 4890 | 261374 | 9943.49 | 0.136744 | 4.46841 | 19.4584 | 3.16966 | 0.00699822 | 7.6817e-05 | 3.92308e-05 | 4(Loss) | true |
