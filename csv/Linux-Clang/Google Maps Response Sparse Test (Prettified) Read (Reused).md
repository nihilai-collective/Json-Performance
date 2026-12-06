
----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4223.72 | 0.0238254 | 1304.46ms | 25388 | 4890 | 9121.25 | 5732.36 | 0.399481 | 1.21409 | 5.56988 | 0.908461 | 0.00169228 | 7.56359e-06 | 1.09547e-06 | 1(Win) | true |
| simdjson (ondemand) | 4070.24 | 0.0636618 | 1332.92ms | 25388 | 80 | 1147.27 | 5948.51 | 0.590548 | 1.27615 | 5.8868 | 0.865566 | 0.00126832 | 1.3786e-05 | 9.84717e-07 | 2(Loss) | true |
