
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1605.44 | 0.0438992 | 1082.56ms | 5094 | 4890 | 8628.86 | 3025.98 | 0.0973248 | 3.25256 | 14.1722 | 2.46329 | 0.00352927 | 4.982e-05 | 4.81741e-06 | 1(Win) | true |
| simdjson (ondemand) | 1314 | 0.0564583 | 1138.31ms | 5094 | 2560 | 11153.8 | 3697.12 | 0.105631 | 3.9535 | 15.1459 | 2.59246 | 0.00443836 | 3.84184e-05 | 4.83105e-06 | 2(Loss) | true |
