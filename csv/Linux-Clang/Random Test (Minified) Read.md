
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1166.16 | 0.0471373 | 9821.43ms | 461466 | 1280 | 4.05045e+07 | 377382 | 0.0247856 | 4.32635 | 20.6253 | 3.89287 | 0.00539367 | 0.0349804 | 2.37118e-05 | 1(Win) | true |
| simdjson (ondemand) | 970.207 | 0.0985563 | 5861.4ms | 461466 | 320 | 6.39542e+07 | 453602 | 0.0610999 | 5.16412 | 21.9385 | 3.88056 | 0.0110735 | 0.0490454 | 8.71543e-06 | 2(Loss) | true |
