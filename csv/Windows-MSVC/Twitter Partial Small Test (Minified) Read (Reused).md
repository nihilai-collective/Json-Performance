
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 5568.64 | 0.107841 | 55.3857ms | 2889 | 4890 | 1392.1 | 494.765 | 0.252169 | 0.417766 | 1(Win) | true |
| Jsonifier | 5482.92 | 0.497512 | 57.1296ms | 2889 | 40 | 250 | 502.5 | 0.165563 | 0.425909 | 2(Loss) | true |
| simdjson (ondemand) | 2978.31 | 0.480007 | 98.9425ms | 2889 | 2560 | 50476.7 | 925.078 | 0.203097 | 0.803061 | 3(Loss) | true |
| Glaze | 2493.36 | 0.317926 | 119.016ms | 2889 | 80 | 987.342 | 1105 | 0.45045 | 0.9624 | 4(Loss) | true |
