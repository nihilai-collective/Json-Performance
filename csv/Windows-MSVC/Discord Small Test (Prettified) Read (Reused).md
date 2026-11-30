
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1987.76 | 0.133157 | 371.262ms | 6701 | 2560 | 46915.6 | 3214.96 | 0.16186 | 1.52035 | 1(Win) | true |
| Glaze | 1957.58 | 0.105746 | 374.942ms | 6701 | 1280 | 15253.9 | 3264.53 | 0.0143609 | 1.54265 | 2(Loss) | true |
| Jsonifier (two-stage) | 1848.55 | 0.0908137 | 392.236ms | 6701 | 4890 | 48198 | 3457.08 | 0.239943 | 1.63426 | 3(Loss) | true |
| simdjson (ondemand) | 1458.61 | 0.077104 | 477.8ms | 6701 | 4890 | 55803.7 | 4381.27 | 0.112875 | 2.07333 | 4(Loss) | true |
