
----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2525.94 | 0.641657 | 187.94ms | 4918 | 1280 | 181697 | 1856.8 | 0.27927 | 1(Win) | true |
| simdjson (reflection) | 2108.44 | 0.285069 | 226.152ms | 4918 | 4890 | 196637 | 2224.48 | 0.0574716 | 2(Loss) | true |
| Glaze | 1168.37 | 0.473198 | 388.275ms | 4604 | 640 | 202386 | 3758 | 0.244213 | 3(Loss) | true |
