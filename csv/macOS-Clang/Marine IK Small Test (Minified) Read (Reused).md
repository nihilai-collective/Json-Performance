
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 940.767 | 0.0927796 | 617.791ms | 4604 | 2560 | 48001.2 | 4667.17 | 0.0888724 | 1(Win) | true |
| Jsonifier (two-stage) | 755.194 | 0.0817107 | 729.476ms | 4604 | 4890 | 110362 | 5814.02 | 0.107942 | 2(Loss) | true |
| Glaze | 445.508 | 0.0694146 | 1125.33ms | 4604 | 30 | 1404.05 | 9855.53 | 0.000676434 | 3(Loss) | true |
| simdjson (ondemand) | 376.128 | 0.0547536 | 1312.87ms | 4604 | 80 | 3268.25 | 11673.5 | 0.0586074 | 4(Loss) | true |
