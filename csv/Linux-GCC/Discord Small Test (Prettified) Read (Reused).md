
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2607.04 | 0.0671342 | 985.962ms | 6701 | 1280 | 3466.42 | 2451.27 | 0.00465341 | 2.01345 | 8.60722 | 1.46426 | 0.00111504 | 4.5469e-05 | 2.0053e-05 | 1(Win) | true |
| simdjson (ondemand) | 2204.46 | 0.0633162 | 1027.43ms | 6701 | 160 | 539.046 | 2898.93 | 0.0735726 | 2.37003 | 9.33816 | 1.56201 | 0.00113789 | 3.17117e-05 | 1.11924e-05 | 2(Loss) | true |
