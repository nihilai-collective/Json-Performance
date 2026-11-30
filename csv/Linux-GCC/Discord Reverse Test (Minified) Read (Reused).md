
----
### Discord Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 767.493 | 0.11196 | 8101.92ms | 56369 | 320 | 1.96793e+06 | 70043.2 | 0.0606378 | 6.59137 | 31.8212 | 6.58548 | 0.0095356 | 2.22307e-05 | 1.0755e-05 | 1(Win) | true |
| simdjson (ondemand) | 202.019 | 0.0637121 | 7084.44ms | 56369 | 1280 | 3.67919e+07 | 266103 | 0.0386158 | 25.0006 | 130.699 | 27.7751 | 0.0306069 | 9.51459e-05 | 5.84597e-05 | 2(Loss) | true |
