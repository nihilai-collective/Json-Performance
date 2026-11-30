
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 949.218 | 0.0588087 | 620.328ms | 4604 | 80 | 591.987 | 4625.61 | 0.0321476 | 1(Win) | true |
| Jsonifier (two-stage) | 726.836 | 0.0724952 | 780.751ms | 4604 | 160 | 3068.57 | 6040.86 | 0.837971 | 2(Loss) | true |
| Glaze | 456.424 | 0.0959249 | 1108.48ms | 4604 | 40 | 3406.1 | 9619.83 | 0.0236435 | 3(Loss) | true |
| simdjson (ondemand) | 337.634 | 0.157779 | 1423.49ms | 4604 | 4890 | 2.05866e+06 | 13004.4 | 1.17522 | 4(Loss) | true |
