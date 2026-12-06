
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 792.007 | 0.0706827 | 695.655ms | 4604 | 80 | 1228.37 | 5543.79 | 0.0941127 | 1(Win) | true |
| Jsonifier (two-stage) | 662.613 | 0.110613 | 804.518ms | 4604 | 30 | 1611.69 | 6626.37 | 0.0216354 | 2(Loss) | true |
| Glaze | 445.589 | 0.0875536 | 1121.2ms | 4604 | 2560 | 190541 | 9853.73 | 0.00319924 | 3(Loss) | true |
| simdjson (ondemand) | 373.163 | 0.0551192 | 1365.16ms | 4604 | 80 | 3364.89 | 11766.2 | 0.145756 | 4(Loss) | true |
