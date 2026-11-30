
----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5260.79 | 0.0254748 | 2707.81ms | 108313 | 2560 | 64050.1 | 19635 | 0.0413456 | 0.963097 | 5.3187 | 0.803782 | 0.000683028 | 4.09332e-06 | 2.31534e-06 | 1(Win) | true |
| simdjson (ondemand) | 4378.58 | 0.0553224 | 3106.11ms | 108313 | 1280 | 218025 | 23591.1 | 0.0721828 | 1.15598 | 5.89594 | 0.716461 | 0.00120903 | 7.047e-06 | 4.94083e-06 | 2(Loss) | true |
