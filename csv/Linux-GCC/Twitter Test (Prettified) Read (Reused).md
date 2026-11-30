
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3259.89 | 0.0412967 | 5614.11ms | 631514 | 1280 | 7.45075e+06 | 184748 | 0.118982 | 1.56236 | 4.97624 | 0.822967 | 0.00381606 | 0.0049099 | 7.86082e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2414.87 | 0.0801243 | 7281.43ms | 631514 | 640 | 2.55556e+07 | 249396 | 0.270169 | 2.11268 | 6.57954 | 0.906932 | 0.0120936 | 0.0135831 | 0.000129038 | 2(Loss) | true |
| simdjson (reflection) | 2390.78 | 0.140411 | 7348.68ms | 631514 | 640 | 8.00707e+07 | 251909 | 0.1877 | 2.1059 | 7.06787 | 0.953499 | 0.00700315 | 0.0242567 | 0.000274422 | 3(Loss) | true |
| Glaze | 2287.72 | 0.0453556 | 7611.28ms | 631514 | 1280 | 1.82487e+07 | 263257 | 0.0488861 | 2.20576 | 8.2328 | 1.47698 | 0.00634076 | 0.00387099 | 2.47223e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1777.24 | 0.0657516 | 9551.63ms | 631514 | 1280 | 6.3547e+07 | 338872 | 0.103266 | 2.84968 | 9.04253 | 1.82184 | 0.00777455 | 0.0217441 | 0.000211593 | 5(Loss) | true |
