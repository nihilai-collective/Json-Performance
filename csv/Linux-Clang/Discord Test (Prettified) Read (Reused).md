
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3440.87 | 0.109578 | 2697.03ms | 83958 | 2560 | 1.66445e+06 | 23269.9 | 0.448084 | 0.718642 | 1(Win) | true |
| Jsonifier (two-stage) | 3245.54 | 0.0752952 | 2839.5ms | 83958 | 4890 | 1.68731e+06 | 24670.3 | 0.290298 | 0.761969 | 2(Loss) | true |
| Glaze | 2128.37 | 0.113616 | 4074.74ms | 83958 | 1280 | 2.33839e+06 | 37619.8 | 0.149311 | 1.16235 | 3(Loss) | true |
| simdjson (ondemand) | 1299.97 | 0.147714 | 6570.42ms | 83958 | 640 | 5.29767e+06 | 61592.8 | 0.411669 | 1.90356 | 4(Loss) | true |
