
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10392.1 | 0.101201 | 4436.53ms | 466906 | 2560 | 4.81356e+06 | 42847.7 | 0.0100776 | 0.238087 | 1(Win) | true |
| Jsonifier (two-stage) | 9961.14 | 0.124291 | 4484.05ms | 466906 | 2560 | 7.90246e+06 | 44701.3 | 0.316918 | 0.248389 | 2(Loss) | true |
| simdjson (ondemand) | 7684.45 | 0.342256 | 5935.29ms | 466906 | 160 | 6.29298e+06 | 57945.1 | 0.564125 | 0.321996 | 3(Loss) | true |
| Glaze | 3271.69 | 0.574293 | 6933.01ms | 466906 | 30 | 1.83275e+07 | 136100 | 0.0159416 | 0.756591 | 4(Loss) | true |
