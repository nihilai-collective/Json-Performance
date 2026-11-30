
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2499.73 | 0.0275113 | 4322.57ms | 83958 | 1280 | 99396.2 | 32030.9 | 0.00863254 | 2.02425 | 9.32523 | 1.65871 | 0.0032937 | 1.16316e-05 | 7.50003e-06 | 1(Win) | true |
| simdjson (ondemand) | 2057.95 | 0.0713552 | 5000.24ms | 83958 | 320 | 246635 | 38906.9 | 0.034445 | 2.45591 | 10.2829 | 1.59474 | 0.00831398 | 1.03474e-05 | 4.46652e-06 | 2(Loss) | true |
