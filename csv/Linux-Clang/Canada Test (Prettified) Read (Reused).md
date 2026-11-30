
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2256.7 | 0.0904502 | 8062.76ms | 5212421 | 30 | 1.19089e+08 | 2.20275e+06 | 0.00308544 | 2.23529 | 10.5677 | 1.88884 | 0.00996983 | 0.0513559 | 0.00164278 | 1(Win) | true |
| simdjson (ondemand) | 2041.46 | 0.0898713 | 8793.14ms | 5212421 | 40 | 1.91558e+08 | 2.435e+06 | 0.0879797 | 2.47346 | 11.328 | 1.7836 | 0.00997076 | 0.0519453 | 0.000557102 | 2(Loss) | true |
