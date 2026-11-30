
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 705.015 | 0.200865 | 8905.13ms | 1834197 | 30 | 7.45121e+08 | 2.48112e+06 | 1.16477 | 3.51169 | 1(Win) | true |
| Jsonifier (two-stage) | 638.775 | 0.145614 | 10013.1ms | 1834197 | 30 | 4.77008e+08 | 2.73841e+06 | 0.246613 | 3.87577 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 187.023 | 0.515444 | 6742.83ms | 1834197 | 40 | 9.29657e+10 | 9.35298e+06 | 3.4836 | 13.2379 | -(Loss) | false |
| simdjson (ondemand) | 117.123 | 0.199575 | 10648.4ms | 1834197 | 40 | 3.55366e+10 | 1.49349e+07 | 1.2254 | 21.1383 | 4(Loss) | true |
