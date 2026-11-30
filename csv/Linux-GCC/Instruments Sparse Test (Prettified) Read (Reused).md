
----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7802.6 | 0.0515466 | 3000.23ms | 183677 | 320 | 42853 | 22449.9 | 0.0292092 | 0.64982 | 3.5845 | 0.476717 | 0.000404055 | 1.44615e-06 | 2.04163e-07 | 1(Win) | true |
| simdjson (ondemand) | 6826.75 | 0.0939237 | 3309.4ms | 183677 | 30 | 17424.2 | 25659.1 | 0.0214395 | 0.741974 | 3.96336 | 0.4501 | 0.000738252 | 1.54256e-05 | 1.2522e-05 | 2(Loss) | true |
