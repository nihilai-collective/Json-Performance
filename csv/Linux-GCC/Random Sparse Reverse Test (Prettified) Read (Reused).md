
----
### Random Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2924.54 | 0.0448851 | 7242.44ms | 728486 | 640 | 7.2763e+06 | 237555 | 0.260071 | 1.73574 | 8.61344 | 1.48398 | 0.00450569 | 0.00273806 | 1.88319e-06 | 1(Win) | true |
| simdjson (ondemand) | 2331.68 | 0.0483303 | 8837.72ms | 728486 | 1280 | 2.65431e+07 | 297956 | 0.048832 | 2.16169 | 9.42744 | 1.52483 | 0.00679976 | 0.00948233 | 8.07111e-06 | 2(Loss) | true |
