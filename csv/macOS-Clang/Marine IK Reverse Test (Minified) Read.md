
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 567.181 | 0.614474 | 9685.23ms | 1834197 | 40 | 1.43653e+10 | 3.08407e+06 | 0.209397 | 1(Win) | true |
| Jsonifier (two-stage) | 551.569 | 0.269872 | 9823.45ms | 1834197 | 160 | 1.172e+10 | 3.17137e+06 | 2.64519 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 417.247 | 1.37489 | 6120.84ms | 1834197 | 30 | 9.96694e+10 | 4.19231e+06 | 8.3504 | -(Loss) | false |
| simdjson (ondemand) | 344.231 | 0.655121 | 7633.21ms | 1834197 | 40 | 4.43299e+10 | 5.08155e+06 | 1.78972 | 4(Loss) | true |
