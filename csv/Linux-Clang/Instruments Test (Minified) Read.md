
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1513.43 | 0.0268085 | 7589.16ms | 108313 | 1280 | 428539 | 68252.3 | 0.0496418 | 3.33527 | 14.7265 | 2.81205 | 0.00390748 | 2.00735e-05 | 1.28822e-05 | 1(Win) | true |
| simdjson (ondemand) | 1442.41 | 0.0933781 | 7930.2ms | 108313 | 4890 | 2.18667e+07 | 71613.1 | 0.00352576 | 3.50716 | 16.4067 | 2.43852 | 0.00608911 | 6.96988e-05 | 2.51128e-05 | 2(Loss) | true |
