
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2191.45 | 0.0527465 | 611.714ms | 11579 | 30 | 211.926 | 5038.93 | 0.164989 | 1.12317 | 1(Win) | true |
| Jsonifier | 2161.67 | 0.0409387 | 598.167ms | 11579 | 30 | 131.206 | 5108.37 | 0.321419 | 1.13903 | 2(Loss) | true |
| simdjson (reflection) | 1818.01 | 0.120903 | 696.835ms | 11579 | 40 | 2157.18 | 6074 | 0.178124 | 1.35579 | 3(Loss) | true |
| simdjson (ondemand) | 1752.23 | 0.1511 | 736.251ms | 11579 | 4890 | 443403 | 6302.03 | 0.190162 | 1.40677 | 4(Loss) | true |
| Glaze | 1563.72 | 0.0750118 | 796.758ms | 11579 | 30 | 841.789 | 7061.73 | 0.237995 | 1.57704 | 5(Loss) | true |
