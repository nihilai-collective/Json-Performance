
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 987.331 | 0.132331 | 7472.1ms | 2090234 | 40 | 2.85527e+08 | 2.01898e+06 | 0.192981 | 5.10799 | 24.3492 | 4.57358 | 0.0266559 | 0.0793621 | 0.000537272 | 1(Win) | true |
| simdjson (ondemand) | 887.312 | 0.0713091 | 8178.2ms | 2090234 | 80 | 2.05313e+08 | 2.24656e+06 | 0.133854 | 5.68688 | 26.4283 | 4.36076 | 0.0223044 | 0.0794384 | 0.00271644 | 2(Loss) | true |
