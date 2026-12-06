
----
### Discord Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1825.84 | 0.0251988 | 3674.46ms | 56369 | 2560 | 140915 | 29442.8 | 0.0101524 | 2.80588 | 13.2084 | 2.51315 | 0.00620699 | 1.89668e-05 | 9.48687e-06 | 1(Win) | true |
| simdjson (ondemand) | 1329.37 | 0.0479256 | 4783.45ms | 56369 | 1280 | 480769 | 40438.6 | 0.0885456 | 3.84949 | 17.4676 | 2.8978 | 0.00719235 | 8.67609e-06 | 2.18981e-06 | 2(Loss) | true |
