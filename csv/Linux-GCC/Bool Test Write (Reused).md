
----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4102.46 | 0.02166 | 28.5161ms | 905 | 2560 | 5.31573 | 210.38 | 0.150912 | 0.530019 | 1(Win) | true |
| simdjson (reflection) | 2579.62 | 0.123352 | 40.5559ms | 905 | 160 | 27.2522 | 334.575 | 0.201342 | 0.888791 | 2(Loss) | true |
| Glaze | 1114.95 | 0.0608341 | 85.6322ms | 905 | 320 | 70.963 | 774.094 | 0.0734191 | 2.14536 | 3(Loss) | true |
