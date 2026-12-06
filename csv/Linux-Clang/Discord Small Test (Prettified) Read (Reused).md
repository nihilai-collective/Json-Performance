
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3301.13 | 0.0722806 | 212.099ms | 6701 | 40 | 78.3173 | 1935.88 | 0.0511995 | 0.73971 | 1(Win) | true |
| Jsonifier (two-stage) | 2609.85 | 0.186928 | 261.563ms | 6701 | 30 | 628.516 | 2448.63 | 0.141375 | 0.937283 | 2(Loss) | true |
| Glaze | 2434.78 | 0.0811799 | 289.452ms | 6701 | 40 | 181.6 | 2624.7 | 0.211263 | 1.00703 | 3(Loss) | true |
| simdjson (ondemand) | 1204.67 | 0.205355 | 567.415ms | 6701 | 1280 | 151903 | 5304.85 | 0.133455 | 2.0446 | 4(Loss) | true |
