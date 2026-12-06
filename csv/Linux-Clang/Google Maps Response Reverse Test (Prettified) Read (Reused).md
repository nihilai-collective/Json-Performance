
----
### Google Maps Response Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1550.12 | 0.0189344 | 2344.41ms | 25388 | 4890 | 42769.8 | 15619.3 | 0.291769 | 3.31161 | 14.1699 | 2.78553 | 0.0069385 | 2.02582e-05 | 9.06181e-06 | 1(Win) | true |
| simdjson (ondemand) | 1539.15 | 0.0269425 | 2353.16ms | 25388 | 2560 | 45984.2 | 15730.7 | 0.0687949 | 3.30199 | 15.4035 | 2.7357 | 0.00728354 | 1.10935e-05 | 2.75413e-06 | 2(Loss) | true |
