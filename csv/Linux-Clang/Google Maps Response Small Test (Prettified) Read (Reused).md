
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3939.02 | 0.1048 | 989.316ms | 9378 | 4890 | 27687.3 | 2270.51 | 0.0648268 | 1.29688 | 5.99446 | 1.15632 | 0.0016689 | 1.63547e-05 | 4.40486e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3224.07 | 0.13237 | 1042.83ms | 9378 | 2560 | 34516.9 | 2773.99 | 0.0851963 | 1.5707 | 7.45617 | 1.1623 | 0.0019435 | 2.59917e-05 | 1.07049e-05 | 2(Loss) | true |
| Glaze | 2681 | 0.192399 | 1093.08ms | 9378 | 30 | 1235.82 | 3335.9 | 0.16261 | 1.88934 | 8.98795 | 1.74163 | 0.00304614 | 8.88605e-05 | 1.42177e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2321.79 | 0.249824 | 1146.87ms | 9378 | 320 | 29634.1 | 3852 | 0.288382 | 2.16422 | 9.50864 | 1.46055 | 0.00190572 | 2.86575e-05 | 1.4662e-05 | 4(Loss) | true |
