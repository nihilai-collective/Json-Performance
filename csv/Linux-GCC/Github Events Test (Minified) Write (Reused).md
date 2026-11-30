
----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13234.8 | 0.128179 | 431.131ms | 58581 | 4890 | 143158 | 4221.22 | 0.19886 | 0.185859 | 1(Win) | true |
| simdjson (reflection) | 11249.8 | 0.0554895 | 517.955ms | 58581 | 40 | 303.741 | 4966.05 | 0.222685 | 0.218972 | 2(Loss) | true |
| Glaze | 7197.75 | 0.141451 | 777.304ms | 58581 | 2560 | 308581 | 7761.76 | 0.335772 | 0.342721 | 3(Loss) | true |
