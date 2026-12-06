
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2290.06 | 0.0373215 | 1292.07ms | 11579 | 4890 | 15837 | 4821.96 | 0.282304 | 2.25579 | 10.987 | 2.02323 | 0.000284434 | 2.56794e-05 | 4.66256e-06 | 1(Win) | true |
| simdjson (ondemand) | 2029.77 | 0.0303955 | 1356.64ms | 11579 | 4890 | 13371.4 | 5440.32 | 0.212835 | 2.54321 | 12.0229 | 1.92193 | 0.000312073 | 2.23061e-05 | 5.40433e-06 | 2(Loss) | true |
