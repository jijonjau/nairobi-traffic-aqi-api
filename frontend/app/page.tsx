import { Suspense } from 'react';

async function getData(path: string){
  const res = await fetch(`${process.env.NEXT_PUBLIC_API_URL}${path}`, 
    // { cache: 'no-store' }
    { next: { revalidate: 60 } }
  );
  return res.json();
}

async function Dashboard(){
  const aqi = await getData('/api/aqi');
  const traffic = await getData('/api/traffic');
  return (
    <div className="mt-6 grid gap-4">
      <div className="border p-4 rounded">PM2.5: {aqi.pm25} — {aqi.created_at}</div>
      <div className="border p-4 rounded">Congestion: {traffic.score} — {traffic.level}</div>
    </div>
  );
}

export default function Home(){
  return (
    <main className="p-8">
      <h1 className="text-2xl font-bold">Nairobi Traffic + AQI</h1>
      <Suspense fallback={<p>Loading...</p>}>
        <Dashboard />
      </Suspense>
    </main>
  );
}