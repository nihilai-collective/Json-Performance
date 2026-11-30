
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2631.15 | 0.0860238 | 1721.71ms | 25388 | 80 | 5012.96 | 9202.02 | 0.326575 | 1.96644 | 8.83244 | 1.51761 | 0.00319935 | 2.11714e-05 | 1.28013e-05 | 1(Win) | true |
| simdjson (ondemand) | 2273.03 | 0.0705718 | 1842.87ms | 25388 | 640 | 36164.9 | 10651.8 | 0.0524578 | 2.2336 | 9.56472 | 1.55802 | 0.00337099 | 1.22474e-05 | 4.98513e-06 | 2(Loss) | true |
