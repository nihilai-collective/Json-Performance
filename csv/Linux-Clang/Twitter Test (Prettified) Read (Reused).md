
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 3476.17 | 0.110565 | 5006.9ms | 631514 | 640 | 2.34846e+07 | 173254 | 0.169952 | 1.4512 | 5.42647 | 0.751644 | 0.00569207 | 0.00195439 | 2.79982e-05 | 1(Win) | true |
| Jsonifier (generic) | 3331.35 | 0.117855 | 5237.51ms | 631514 | 640 | 2.90537e+07 | 180785 | 0.0690608 | 1.53536 | 5.35896 | 0.861902 | 0.00797377 | 0.000736994 | 1.00997e-05 | 2(Loss) | true |
