
----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 24848.3 | 0.0609344 | 756.314ms | 9249 | 1280 | 59.8868 | 354.975 | 0.192284 | 0.228508 | 0.701481 | 0.0864958 | 0.00010812 | 8.70026e-06 | 1.26703e-06 | 1(Win) | true |
| Glaze | 3357.71 | 0.334246 | 990.338ms | 9249 | 2560 | 197368 | 2626.95 | 0.337505 | 1.54915 | 3.78917 | 0.623635 | 0.000330779 | 3.95313e-05 | 1.21635e-05 | 2(Loss) | true |
| simdjson (reflection) | 499.951 | 0.052586 | 2500.76ms | 9249 | 4890 | 420905 | 17642.8 | 0.00894094 | 10.2124 | 40.7913 | 8.29095 | 0.0163497 | 9.01662e-05 | 4.2253e-05 | 3(Loss) | true |
