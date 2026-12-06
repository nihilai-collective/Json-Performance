
----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26697.5 | 0.157394 | 35.4636ms | 9249 | 80 | 21.6328 | 330.387 | 0.0340393 | 0.0851646 | 1(Win) | true |
| Glaze | 3765.38 | 0.163162 | 239.005ms | 9249 | 30 | 438.257 | 2342.53 | 0.0284673 | 0.649832 | 2(Loss) | true |
| simdjson (reflection) | 559.793 | 0.218416 | 1640.84ms | 9249 | 320 | 379013 | 15756.8 | 0.078798 | 4.41553 | 3(Loss) | true |
