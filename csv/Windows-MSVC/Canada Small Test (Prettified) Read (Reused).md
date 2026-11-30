
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1653.84 | 0.0597191 | 810.571ms | 11579 | 4890 | 77748.5 | 6676.95 | 0.0175504 | 1.83268 | 1(Win) | true |
| Jsonifier (two-stage) | 1644.89 | 0.128802 | 807.782ms | 11579 | 640 | 47851.5 | 6713.28 | 0.0861908 | 1.84211 | 2(Loss) | true |
| simdjson (ondemand) | 943.825 | 0.0777121 | 1313.02ms | 11579 | 4890 | 404246 | 11699.8 | 0.0224272 | 3.21442 | 3(Loss) | true |
| Glaze | 833.768 | 0.0662444 | 1456.88ms | 11579 | 4890 | 376409 | 13244.2 | 0.189665 | 3.63962 | 4(Loss) | true |
