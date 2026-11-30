
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6980.14 | 0.160071 | 781.501ms | 3808 | 40 | 27.7429 | 520.275 | 0.110641 | 0.78236 | 3.15835 | 0.398897 | 0.000262605 | 5.2521e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 6889.19 | 0.33026 | 786.293ms | 3808 | 640 | 1939.77 | 527.144 | 0.162759 | 0.791739 | 3.13866 | 0.332721 | 0.000535468 | 1.76438e-05 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 6828.74 | 0.219585 | 784.982ms | 3808 | 4890 | 6668.49 | 531.81 | 0.290274 | 0.797139 | 3.15835 | 0.398897 | 0.000279521 | 3.96324e-05 | 4.13509e-06 | 3(Loss) | true |
| Glaze | 3430.5 | 0.121548 | 841.161ms | 3808 | 4890 | 8096.27 | 1058.62 | 0.415048 | 1.53101 | 6.42227 | 1.19433 | 0.000315556 | 3.40474e-05 | 4.77952e-06 | 4(Loss) | true |
