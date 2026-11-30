
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3579.69 | 0.0984806 | 2620.2ms | 56369 | 2560 | 559927 | 15017.4 | 0.0668734 | 1.40945 | 6.74612 | 1.36935 | 0.0017296 | 1.75878e-05 | 8.74539e-06 | 1(Win) | true |
| Glaze | 2916.99 | 0.207447 | 2946.23ms | 56369 | 320 | 467708 | 18429.2 | 0.577099 | 1.72199 | 9.24382 | 1.78673 | 0.00258165 | 1.28062e-05 | 3.60349e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2361.95 | 0.0836904 | 3403.18ms | 56369 | 2560 | 928820 | 22759.9 | 0.160412 | 2.12603 | 10.8596 | 1.82004 | 0.00262649 | 2.1413e-05 | 9.05723e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1092.94 | 0.111486 | 6080.7ms | 56369 | 1280 | 3.84895e+06 | 49186.3 | 0.150916 | 4.55795 | 20.0613 | 3.07611 | 0.00962608 | 2.61114e-05 | 9.6324e-06 | 4(Loss) | true |
