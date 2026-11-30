
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2875.68 | 0.202795 | 907.61ms | 4390 | 40 | 348.676 | 1455.88 | 0.266873 | 1.77495 | 8.53349 | 1.58041 | 0.00125285 | 5.12528e-05 | 2.84738e-05 | 1(Win) | true |
| Glaze | 1958.51 | 0.0998317 | 969.642ms | 4390 | 4890 | 22270.1 | 2137.66 | 0.278511 | 2.59769 | 12.2786 | 2.32438 | 0.000261144 | 3.34931e-05 | 5.68312e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 1781.75 | 0.102832 | 1000.13ms | 4390 | 4890 | 28549.9 | 2349.74 | 0.323058 | 2.85448 | 13.7271 | 2.20137 | 0.00266478 | 0.000122094 | 6.82905e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1167.78 | 0.0806724 | 1122.75ms | 4390 | 4890 | 40903.8 | 3585.11 | 0.180982 | 4.35886 | 18.8649 | 3.03326 | 0.00392862 | 5.54337e-05 | 1.25308e-05 | 4(Loss) | true |
