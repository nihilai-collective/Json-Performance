
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 766.247 | 0.143648 | 114.765ms | 905 | 2560 | 6701.92 | 1126.37 | 0.121233 | 3.89788 | 1(Win) | true |
| Glaze | 715.41 | 0.216493 | 120.765ms | 905 | 1280 | 8731.41 | 1206.41 | 0.390066 | 4.18753 | 2(Loss) | true |
| simdjson (ondemand) | 181.984 | 0.0507427 | 476.958ms | 905 | 2560 | 14825.7 | 4742.58 | 0.0510927 | 16.637 | 3(Loss) | true |
