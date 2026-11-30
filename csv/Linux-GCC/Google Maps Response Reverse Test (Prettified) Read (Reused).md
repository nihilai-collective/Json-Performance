
----
### Google Maps Response Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1737.7 | 0.167315 | 2172.35ms | 25388 | 80 | 43477.6 | 13933.3 | 0.0906025 | 2.91683 | 13.7402 | 2.65795 | 0.00654098 | 1.72326e-05 | 1.13242e-05 | 1(Win) | true |
| simdjson (ondemand) | 1560.88 | 0.0262637 | 2346.35ms | 25388 | 2560 | 42488.5 | 15511.7 | 0.0345322 | 3.26765 | 14.6821 | 2.74724 | 0.00650493 | 2.0756e-05 | 9.21634e-06 | 2(Loss) | true |
