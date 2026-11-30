
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8541.46 | 0.205843 | 7240.9ms | 631514 | 30 | 631966 | 70510 | 0.146337 | 0.355691 | 1(Win) | true |
| Jsonifier | 8502.52 | 0.0675733 | 7235.41ms | 631514 | 2560 | 5.8649e+06 | 70832.9 | 0.131368 | 0.357325 | 2(Loss) | true |
| simdjson (ondemand) | 5428.28 | 0.111603 | 5744.12ms | 631514 | 640 | 9.81242e+06 | 110948 | 0.0442406 | 0.559778 | 3(Loss) | true |
| Glaze | 3748.13 | 0.150668 | 8316.27ms | 631514 | 320 | 1.87556e+07 | 160682 | 0.0439725 | 0.810754 | 4(Loss) | true |
