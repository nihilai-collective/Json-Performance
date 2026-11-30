
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 605.629 | 0.260203 | 913.543ms | 4604 | 2560 | 911004 | 7249.84 | 0.444149 | 4.0711 | 1(Win) | true |
| Jsonifier (two-stage) | 530.28 | 0.131164 | 1023.86ms | 4604 | 40 | 4717.95 | 8280 | 0.0402739 | 4.65135 | 2(Loss) | true |
| simdjson (ondemand) | 184.571 | 0.195736 | 2576.18ms | 4604 | 1280 | 2.77522e+06 | 23788.8 | 0.476153 | 13.3973 | 3(Loss) | true |
| Glaze | 162.484 | 0.070722 | 2970.97ms | 4604 | 40 | 14609 | 27022.5 | 0.182279 | 15.2201 | 4(Loss) | true |
