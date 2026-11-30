
----
### Canada Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5648.84 | 0.0700387 | 9214.96ms | 2090234 | 640 | 3.90955e+07 | 352887 | 0.0137596 | 0.8932 | 4.62832 | 0.756385 | 0.00660273 | 0.076141 | 4.12259e-06 | 1(Win) | true |
| simdjson (ondemand) | 5410.61 | 0.0553448 | 9611.41ms | 2090234 | 1280 | 5.32183e+07 | 368425 | 0.09091 | 0.934163 | 5.10597 | 0.738338 | 0.0028505 | 0.0733816 | 6.88656e-06 | 2(Loss) | true |
