
----
### Discord Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1076.89 | 0.041496 | 1344.87ms | 6701 | 160 | 970.213 | 5934.27 | 0.0805296 | 4.81791 | 20.8144 | 4.15341 | 0.00466815 | 2.23847e-05 | 7.46157e-06 | 1(Win) | true |
| simdjson (ondemand) | 316.963 | 0.0256735 | 2770.33ms | 6701 | 4890 | 131021 | 20161.9 | 0.0487277 | 16.1425 | 82.4277 | 15.8014 | 0.0318708 | 4.95912e-05 | 7.81253e-06 | 2(Loss) | true |
