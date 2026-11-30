
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 718.575 | 0.143021 | 741.471ms | 4604 | 320 | 24438.8 | 6110.31 | 0.0255781 | 4.21596 | 1(Win) | true |
| Jsonifier (two-stage) | 601.133 | 0.149857 | 862.959ms | 4604 | 2560 | 306705 | 7304.06 | 0.0845707 | 5.04159 | 2(Loss) | true |
| simdjson (ondemand) | 360.338 | 0.0701676 | 1330.32ms | 4604 | 80 | 5848.1 | 12185 | 0.0205128 | 8.415 | 3(Loss) | true |
| Glaze | 322.597 | 0.121462 | 1485.08ms | 4604 | 4890 | 1.33641e+06 | 13610.5 | 0.0103584 | 9.40695 | 4(Loss) | true |
