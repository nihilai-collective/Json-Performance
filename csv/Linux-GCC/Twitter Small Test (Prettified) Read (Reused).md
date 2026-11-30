
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3390.91 | 0.0993329 | 832.081ms | 3808 | 2560 | 2897.26 | 1070.98 | 0.318129 | 1.56972 | 4.84297 | 0.777312 | 0.000264964 | 6.57538e-05 | 3.55953e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2821.89 | 0.0942107 | 851.856ms | 3808 | 4890 | 7188.23 | 1286.93 | 0.206309 | 1.88095 | 6.47505 | 0.859244 | 0.000265559 | 7.14243e-05 | 3.69473e-05 | 2(Loss) | true |
| simdjson (reflection) | 2761.71 | 0.194741 | 855.335ms | 3808 | 320 | 2098.48 | 1314.98 | 0.254929 | 1.9236 | 6.92883 | 0.894433 | 0.00026917 | 6.15481e-05 | 2.70811e-05 | 3(Loss) | true |
| Glaze | 2546.9 | 0.037881 | 865.63ms | 3808 | 4890 | 1426.66 | 1425.88 | 0.0557386 | 2.07488 | 8.01129 | 1.41439 | 0.000264431 | 4.02231e-05 | 1.93329e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1857.34 | 0.119404 | 922.483ms | 3808 | 1280 | 6976.81 | 1955.27 | 0.05641 | 2.82701 | 9.13997 | 1.76103 | 0.000268144 | 4.49301e-05 | 9.64253e-06 | 5(Loss) | true |
