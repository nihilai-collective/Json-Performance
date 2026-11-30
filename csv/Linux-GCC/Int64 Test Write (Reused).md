
----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3091.36 | 0.0979979 | 51.2442ms | 1313 | 160 | 25.2107 | 405.056 | 0.0786309 | 0.7493 | 1(Win) | true |
| simdjson (reflection) | 2425.4 | 0.157845 | 60.0406ms | 1313 | 40 | 26.5635 | 516.275 | 0.0951429 | 0.967251 | 2(Loss) | true |
| Glaze | 1307.84 | 0.0957634 | 103.471ms | 1313 | 30 | 25.2195 | 957.433 | 0.177874 | 1.8363 | 3(Loss) | true |
