
----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8011.66 | 0.0285444 | 5031.92ms | 360584 | 4890 | 734039 | 42922.4 | 0.0326358 | 0.629391 | 2.94194 | 0.377887 | 0.000847092 | 2.82205e-06 | 1.33276e-06 | 1(Win) | true |
| simdjson (ondemand) | 7415.6 | 0.042428 | 5373.55ms | 360584 | 1280 | 495491 | 46372.5 | 0.0997426 | 0.679854 | 3.19751 | 0.336037 | 0.000785921 | 2.11246e-06 | 1.12448e-06 | 2(Loss) | true |
